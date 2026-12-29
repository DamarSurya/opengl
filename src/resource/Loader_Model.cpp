#include "Loader_Model.hpp"
#include "ResourceManager.hpp"
#include "graphics/Model.hpp"

namespace rona {
auto LoadingInfo_Model::TypeIndex() const -> std::type_index {
  return typeid(Model);
}
auto Loader_Model::Load(std::unique_ptr<ResourceLoadingInfo> loadingInfo) -> std::unique_ptr<ResourceInterface> {
  auto* info = static_cast<LoadingInfo_Model*>(loadingInfo.get());
    
  return std::make_unique<Model>(Model(std::string(loadingInfo->Path()), 0));
}
} // namespace rona
