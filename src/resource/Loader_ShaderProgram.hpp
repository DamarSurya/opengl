#pragma once
#include "ResourceLoader.hpp"
#include "graphics/ShaderProgram.hpp"

namespace rona {
class LoadingInfo_ShaderProgram : public ResourceLoadingInfo {
public:
  std::string dirPath;
  ShaderType type;

  LoadingInfo_ShaderProgram(const std::string& p_dirPath, ShaderType p_type) : dirPath(p_dirPath), type(p_type) {}
  auto Path() const -> std::string_view override { return std::string_view(dirPath); }
  auto TypeIndex() const -> std::type_index override { return typeid(ShaderProgram); }
};
class Loader_ShaderProgram : public ResourceLoader {
public:
  Loader_ShaderProgram() = default;
  auto Load(std::unique_ptr<ResourceLoadingInfo> loadingInfo) -> std::unique_ptr<ResourceInterface> override;
private:
};
} // namespace rona
