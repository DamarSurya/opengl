#pragma once
#include "types/Types.hpp"

namespace rona {

using ResourceHandleID_t = ui32;
using ResourceHandleGenerationID_t = ui32;

constexpr auto INVALID_RESOURCE_HANDLE_ID = ~ResourceHandleID_t{0};

template <typename T>
class ResourceHandle {
public:
  using Type = T;

  ResourceHandle() = default;
  auto id() const noexcept -> ResourceHandleID_t { return this->_id; }
  auto generation() const noexcept -> ResourceHandleGenerationID_t { return this->_generation; }

  auto IsValid() noexcept -> bool { return id() != INVALID_RESOURCE_HANDLE_ID; }

  auto operator==(const ResourceHandle<T> rhs) noexcept -> bool {
    return this->id() == rhs.id() && this->generation() == rhs.generation();
  }

private:
  friend class ResourceManager;
  ResourceHandleID_t _id{INVALID_RESOURCE_HANDLE_ID};
  ResourceHandleGenerationID_t _generation{0};

  ResourceHandle(ResourceHandleID_t p_id, ResourceHandleGenerationID_t p_gen) : _id(p_id), _generation(p_gen) {}

};


} // namespace rona
