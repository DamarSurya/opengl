#include "SceneInterface.hpp"

namespace rona {

auto SceneInterface::GetEngine() -> Engine* {
  return _enginePtr;
}
} // namespace rona
