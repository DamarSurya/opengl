#pragma once
#include <memory>

#include "ResourceInterface.hpp"
#include "ResourceLoadingInfo.hpp"


namespace rona {
class ResourceLoader {
public:
  virtual ~ResourceLoader() {}
  virtual auto Load(std::unique_ptr<ResourceLoadingInfo> loadingInfo) -> std::unique_ptr<ResourceInterface> = 0;
};
} // namespace rona
