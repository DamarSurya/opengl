#pragma once
#include "math/math.hpp"
#include "Frustum.hpp"

namespace rona {
class CameraInterface {
public:
  virtual ~CameraInterface() {}
 
  virtual auto GetViewPosition() const noexcept -> math::vector3 = 0;
  virtual auto GetViewMatrix() const noexcept -> math::matrix4 = 0;
  virtual auto GetFrustum() const noexcept -> const Frustum& = 0;
};
}
