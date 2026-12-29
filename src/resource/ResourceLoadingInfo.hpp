#pragma once
#include <typeindex>
#include <string_view>

namespace rona {
class ResourceLoadingInfo {
public:
  virtual ~ResourceLoadingInfo() {}
  virtual auto Path() const -> std::string_view { return "";}
  virtual auto TypeIndex() const -> std::type_index { return typeid(ResourceLoadingInfo); }
  
};
} // namespace rona
