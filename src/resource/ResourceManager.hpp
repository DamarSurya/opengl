#pragma once
#include <memory>
#include <typeindex>
#include <type_traits>
#include <unordered_map>

#include "ResourceHandle.hpp"
#include "ResourceInterface.hpp"
#include "ResourceLoader.hpp"
#include "ResourceLoadingInfo.hpp"





namespace rona {
using ResourceTypeID_t = ui16;

class ResourceManager {
public:
  struct Resource {
    std::unique_ptr<ResourceInterface> value;
    ui64 hash{0};
  };

  static auto Instance() -> ResourceManager&;

  ~ResourceManager();
  auto Destroy() -> void;

  template <typename T>
    requires std::is_base_of_v<ResourceInterface, T>
  auto IsResourceRegistered() -> bool;
  template <typename T>
    requires std::is_base_of_v<ResourceInterface, T>
  auto RegisterResource(std::unique_ptr<ResourceLoader> loader) -> bool;
  template <typename T>
    requires std::is_base_of_v<ResourceInterface, T>
  auto UnRegResource() -> bool;
  template <typename T>
    requires std::is_base_of_v<ResourceInterface, T>
  auto GetLoader() -> ResourceLoader*;


  template <typename T, typename U = std::remove_cvref_t<T>>
    requires std::is_base_of_v<ResourceInterface, U>
  auto Create(T&& value) -> ResourceHandle<U>;
  template <typename T>
    requires std::is_base_of_v<ResourceInterface, T>
  auto Load(const ResourceLoadingInfo& loadingInfo) -> ResourceHandle<T>;
  template <typename T>
  auto Get(const ResourceHandle<T>& handle) -> T*;
  template <typename T>
  auto Remove(const ResourceHandle<T>& handle) -> bool;
  template <typename T>
  auto IsAlive(const ResourceHandle<T>& handle);
   
  ResourceManager(ResourceManager&& ) = delete;
  ResourceManager(const ResourceManager& ) = delete;
  auto operator=(ResourceManager&& ) = delete;
  auto operator=(const ResourceManager& ) = delete;
private:
  std::unordered_map<ResourceHandleID_t, Resource> _resources;
  std::unordered_map<ResourceTypeID_t, std::unique_ptr<ResourceLoader>> _loader;
  std::unordered_map<ui64, ResourceHandleID_t> _cache;
  ResourceHandleID_t _id_counter{0};

  ResourceManager() = default;

  auto GetNewHandleID() noexcept -> ResourceHandleID_t;

  auto ResourceTypeID_Counter() noexcept -> ResourceTypeID_t;
  template <typename T>
    requires std::is_base_of_v<ResourceInterface, T>
  auto GetResourceTypeID() noexcept -> ResourceTypeID_t;

};
inline auto GetResourceManager() -> decltype(auto) {
  return ResourceManager::Instance();
}
} // namespace rona
#include "ResourceManager.inl"
