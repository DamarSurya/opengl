#include "Loader_ShaderProgram.hpp"
#include "logger/Logger.hpp"
namespace rona {

auto Loader_ShaderProgram::Load(const ResourceLoadingInfo& loadingInfo) -> std::unique_ptr<ResourceInterface> {
  const auto& info = static_cast<const LoadingInfo_ShaderProgram&>(loadingInfo);
  return std::make_unique<ShaderProgram>(LoadShader_VSFS(info.dirPath));
}

} // namespace rona
