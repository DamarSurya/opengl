#pragma once
#include "ResourceLoader.hpp"
namespace rona {

class LoadingInfo_Model : public ResourceLoadingInfo {
public:
  std::string path;
  unsigned int flags{0};
  
  LoadingInfo_Model() = default;
  LoadingInfo_Model(const std::string& p_path, unsigned int p_flags) : path(p_path), flags(p_flags) {};
  auto Path() const -> std::string_view override { return std::string_view(path); }
  auto TypeIndex() const -> std::type_index override;

};

class Loader_Model : public ResourceLoader {
public:
  
  Loader_Model() = default;
  auto Load(std::unique_ptr<ResourceLoadingInfo> loadingInfo) -> std::unique_ptr<ResourceInterface> override;

private:

};
} // namespace rona
