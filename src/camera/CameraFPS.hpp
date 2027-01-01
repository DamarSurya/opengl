#pragma once
#include "CameraInterface.hpp"
#include "math/math.hpp"
#include "Frustum.hpp"

namespace rona {
class CameraFPS : public CameraInterface {
public:
  Frustum frustum;
  math::matrix4 view;
  math::vector3 position;
  math::vector3 target;
  math::vector3 up;
  float yaw{90.0f};
  float pitch{0.0f};
  float speed{0.2f};
  float sensitivity{0.1};

  

  CameraFPS() = default;
  CameraFPS(const Frustum& p_frustum, const math::vector3& p_position, const math::vector3& p_target, const math::vector3& p_up) :
    frustum(p_frustum), position(p_position), target(p_target), up(p_up) {}

  auto Update() -> void;
  auto Calculate() -> void;

  auto GetViewPosition() const noexcept -> math::vector3 override;
  auto GetViewMatrix() const noexcept -> math::matrix4 override;
  auto GetFrustum() const noexcept -> const Frustum& override;


};
} // namespace rona
