#include "Loader_ShaderProgram.hpp"
#include "logger/Logger.hpp"
namespace rona {

auto Loader_ShaderProgram::Load(std::unique_ptr<ResourceLoadingInfo> loadingInfo) -> std::unique_ptr<ResourceInterface> {
  Logger::Debug("{}", loadingInfo->Path());
  return std::make_unique<ShaderProgram>(LoadShader_VSFS(loadingInfo->Path()));
}

} // namespace rona
