#include "ResourceManager.hpp"
#include <filesystem>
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
  requires std::is_base_of_v<ResourceInterface, T>
inline auto ResourceManager::IsResourceRegistered() -> bool {
  return _loader.find(GetResourceTypeID<T>()) != _loader.end();
}
template <typename T>
  requires std::is_base_of_v<ResourceInterface, T>
inline auto ResourceManager::RegisterResource(std::unique_ptr<ResourceLoader> loader) -> bool {
  if (IsResourceRegistered<T>()) {
    Logger::Debug("ResourceManager::RegisterResource(): Resource already registred.");
    return false;
  }
  auto resourceID = GetResourceTypeID<T>();
  Logger::Debug("ResourceManager::RegisterResource(): Registering resource and loader. ResourceID: {}, Name: {}.", resourceID, typeid(T).name());
  _loader.emplace(resourceID, std::move(loader));
  return true;
}
template <typename T>
  requires std::is_base_of_v<ResourceInterface, T>
inline auto ResourceManager::UnRegResource() -> bool {
  auto resourceID = GetResourceTypeID<T>();
  Logger::Debug("ResourceManager::UnRegResource(): Unregistering resource... ResourceID: {}, Name: {}.", resourceID, typeid(T).name());
  if (!IsResourceRegistered<T>()) {
    Logger::Error("ResourceManager::UnRegResource(): Resource not registered. ResourceID: {}, Name: {}.", resourceID, typeid(T).name());
    return false;
  }
  _loader.erase(resourceID);
  Logger::Debug("ResourceManager::UnRegResource(): Unregistering resource complete.");
  return true;
}
template <typename T>
  requires std::is_base_of_v<ResourceInterface, T>
inline auto ResourceManager::GetLoader() -> ResourceLoader* {
  auto resourceID = IsResourceRegistered<T>();
  Logger::Debug("ResourceManager::GetLoader(): Searching loader... ResourceID: {}, Name: {}.", resourceID, typeid(T).name());
  if (_loader.find(resourceID) == _loader.end()) {
    Logger::Error("ResourceManager::GetLoader(): loader does not exist, return null. ResourceID: {}, Name: {}.", resourceID, typeid(T).name());
    return nullptr;
  }
  Logger::Debug("ResourceManager::GetLoader(): Loader found, returning loader. ResourceID: {}, Name: {}.", resourceID, typeid(T).name());
  return _loader[GetResourceTypeID<T>()].get();
}
template <typename T, typename U>
  requires std::is_base_of_v<ResourceInterface, U>
inline auto ResourceManager::Create(T&& value) -> ResourceHandle<U> {
  auto id = GetNewHandleID();
  _resources.emplace(id, Resource{std::make_unique<ResourceInterface>(std::forward<T>(value)), 0});

  return ResourceHandle<U>(id, 0);
} 

template <typename T>
  requires std::is_base_of_v<ResourceInterface, T>
inline auto ResourceManager::Load(const ResourceLoadingInfo& loadingInfo) -> ResourceHandle<T> {
  auto resourceID = GetResourceTypeID<T>();
  std::string path(std::filesystem::weakly_canonical(loadingInfo.Path()).string());
  std::type_index resourceTypeid = typeid(T);
  Logger::Debug("ResourceManager::Load(): Loading Resource from: {}. ResourceID: {}, Name: {}.", path, resourceID, resourceTypeid.name());

  std::type_index loadingInfoTypeid = loadingInfo.TypeIndex();
  if (loadingInfoTypeid != resourceTypeid) {
    Logger::Error("ResourceManager::Load(): Loading info does not match for its type, LoadingInfo type name: {}. ResourceID: {}, Name: {}.", loadingInfoTypeid.name(), resourceID, resourceTypeid.name());
    throw Exception("ResourceManager::Load(): Loading info does not matched.");
  }

  Logger::Debug("ResourceManager::Load(): Looking for path cache. ResourceID: {}, Name: {}.", resourceID, resourceTypeid.name());
  auto it = _cache.find(StringHash64(path));
  if (it != _cache.end()) {
    Logger::Debug("ResourceManager::Load(): Path cache found, id: {}. ResourceID: {}, Name: {}.", it->second, resourceID, resourceTypeid.name());
    return ResourceHandle<T>(it->second, 0);
  }

  auto* loader = GetLoader<T>();
  if (loader == nullptr) {
    throw Exception("Loader not exist.");
  }

  try {
    Logger::Debug("ResourceManager::Load(): Loading...");
    auto loadResult = loader->Load(loadingInfo);
    Logger::Debug("ResourceManager::Load(): Resource loaded.");
    auto id = GetNewHandleID();
    auto hash = StringHash64(path);
    _resources.emplace(id, Resource{std::move(loadResult), hash});
    _cache.emplace(hash, id);

    Logger::Debug("ResourceManager::Load(): Loading resource complete, id: {}. ResourceID: {}, Name: {}.", id, resourceID, resourceTypeid.name());
    return ResourceHandle<T>(id, 0);
  } catch (const std::exception& e) {
    Logger::Debug("ResourceManager::Load(): Exception caught from loader.");
    throw;
  }
}

template <typename T>
inline auto ResourceManager::Get(const ResourceHandle<T>& handle) -> T* {
  if (!IsAlive(handle)) {
    return nullptr;
  }
  return static_cast<T*>(_resources[handle.id()].value.get());
}

template <typename T>
inline auto ResourceManager::Remove(const ResourceHandle<T>& handle) -> bool {
  Logger::Debug("ResourceManager::Remove(): Removing resource, id: {}. ResourceID: {}, Name: {}.", handle.id(), GetResourceTypeID<T>(), typeid(T).name());
  ui64 hash{};
  {
    auto it = _resources.find(handle.id());
    if (it == _resources.end()) {
      return false;
    }
    hash = it->second.hash;
    _resources.erase(it);
  }
  auto it = _cache.find(hash);
  if (it == _cache.end()) {
    Logger::Error("ResourceManager::Remove(): Cache not found.");
    return false;
  }
  _cache.erase(it);
  Logger::Debug("ResourceManager::Remove(): Resource removed, id: {}. ResourceID: {}, Name: {}.", handle.id(), GetResourceTypeID<T>(), typeid(T).name());
  return true;
}
template <typename T>
inline auto ResourceManager::IsAlive(const ResourceHandle<T>& handle) {
  return _resources.find(handle.id()) != _resources.end();
}

inline auto ResourceManager::GetNewHandleID() noexcept -> ResourceHandleID_t {
  return _id_counter++;
}
inline auto ResourceManager::ResourceTypeID_Counter() noexcept -> ResourceTypeID_t {
  static ResourceTypeID_t counter = 0;
  return counter++;
}
template <typename T>
  requires std::is_base_of_v<ResourceInterface, T>
inline auto ResourceManager::GetResourceTypeID() noexcept -> ResourceTypeID_t {
  static auto id = ResourceTypeID_Counter();
  return id;
}
} // namespace rona
