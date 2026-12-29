#include "ResourceManager.hpp"
#include <type_traits>

#include "error/Exception.hpp"
#include "logger/Logger.hpp"
#include "misc/string_hash.hpp"

namespace rona {
inline auto ResourceManager::Instance() -> ResourceManager& {
  static auto obj = ResourceManager();
  return obj;
}

inline ResourceManager::~ResourceManager() {
  Destroy();
}
inline auto ResourceManager::Destroy() -> void {

  _resources.clear();
  _loader.clear();
  _cache.clear();
}

template <typename T>
inline auto ResourceManager::IsResourceRegistered() -> bool {
  static_assert(std::is_base_of_v<ResourceInterface, T>);
  return _loader.find(GetResourceTypeID()) != _loader.end();
}
template <typename T>
inline auto ResourceManager::RegisterResource(std::unique_ptr<ResourceLoader> loader) -> bool {
  static_assert(std::is_base_of_v<ResourceInterface, T>);
  if (IsResourceRegistered<T>()) {
    return false;
  }
  Logger::Debug("ResourceManager::RegisterResource(): Registering resource and loader.");
  _loader.emplace(GetResourceTypeID(), std::move(loader));
  return true;
}
template <typename T>
inline auto ResourceManager::UnRegResource() -> bool {
  static_assert(std::is_base_of_v<ResourceInterface, T>);
  if (!IsResourceRegistered<T>())
    return false;
  auto it = this->_loader.find(GetResourceTypeID<T>());
  if (it == this->_loader.end()) {
    return false;
  }
  _loader.erase(it);
  return true;
}
template <typename T>
inline auto ResourceManager::GetLoader() -> ResourceLoader* {
  static_assert(std::is_base_of_v<ResourceInterface, T>);
  if (_loader.find(IsResourceRegistered<T>()) == _loader.end())
    return nullptr;
  return _loader[GetResourceTypeID()].get();
}

template <typename T, typename T_LoadingInfo>
  requires std::is_base_of_v<ResourceLoadingInfo, T_LoadingInfo>
inline auto ResourceManager::Load(T_LoadingInfo loadingInfo) -> ResourceHandle<T> {
  static_assert(std::is_base_of_v<ResourceInterface, T>);
  if (loadingInfo.TypeIndex() != typeid(T)) {
    throw Exception("ResourceManager::Load(): Loading info does not matched.");
  }

  std::string path(loadingInfo.Path());
  Logger::Debug("ResourceManager::Load(): Loading Resource from: {}", path);
  auto it = _cache.find(StringHash64(path));
  if (it != _cache.end()) {
    Logger::Debug("ResourceManager::Load(): cache found, returning result.");
    return ResourceHandle<T>(it->second, 0);
  }

  auto* loader = GetLoader<T>();
  if (loader == nullptr) {
    throw Exception("Loader not exist.");
  }

  try {
    Logger::Debug("ResourceManager::Load(): Loading...");
    auto loadResult = loader->Load(std::make_unique<ResourceLoadingInfo>(std::move(loadingInfo)));
    Logger::Debug("ResourceManager::Load(): Resource loaded.");
    auto id = _id_counter++;
    auto hash = StringHash64(path);
    _resources.emplace(id, Resource{std::move(loadResult), hash});
    _cache.emplace(hash, id);

    return ResourceHandle<T>(id, 0);
  } catch (const std::exception& e) {
    Logger::Debug("ResourceManager::Load(): Exception caught from loader.");
    throw;
  }
}

template <typename T>
inline auto ResourceManager::Get(const ResourceHandle<T>& handle) -> T* {
  if (!IsAlive(handle))
    return nullptr;
  return static_cast<T*>(_resources[handle.id()].value.get());
}

template <typename T>
inline auto ResourceManager::Remove(const ResourceHandle<T>& handle) -> bool {
  ui64 hash{};
  {
    auto it = _resources.find(handle.id());
    if (it == _resources.end())
      return false;
    hash = it->second.hash;
    _resources.erase(it);
  }
  auto it = _cache.find(hash);
  if (it == _cache.end()) {
    Logger::Error("ResourceManager::Remove(): Cache not found.");
    return false;
  }
  _cache.erase(it);
  return true;
}
template <typename T>
inline auto ResourceManager::IsAlive(const ResourceHandle<T>& handle) {
  return _resources.find(handle.id()) != _resources.end();
}

inline auto ResourceManager::GenerateNewHandleID() noexcept -> ResourceHandleID_t {
  return _id_counter++;
}
inline auto ResourceManager::ResourceTypeID_Counter() noexcept -> ResourceTypeID_t {
  static ResourceTypeID_t counter = 0;
  Logger::Debug("Counter: {}", counter);
  return counter++;
}
inline auto ResourceManager::GetResourceTypeID() noexcept -> ResourceTypeID_t {
  static auto id = ResourceTypeID_Counter();
  Logger::Debug("ResourceID: {}", id);
  return id;
}
} // namespace rona
