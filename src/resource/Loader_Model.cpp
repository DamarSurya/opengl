#include "Loader_Model.hpp"
#include "ResourceManager.hpp"
#include "graphics/Model.hpp"

namespace rona {
auto LoadingInfo_Model::TypeIndex() const -> std::type_index {
  return typeid(Model);
}
auto Loader_Model::Load(const ResourceLoadingInfo& loadingInfo) -> std::unique_ptr<ResourceInterface> {
  const auto& info = static_cast<const LoadingInfo_Model&>(loadingInfo);
    
  return std::make_unique<Model>(info.path, info.flags);
}
} // namespace rona
