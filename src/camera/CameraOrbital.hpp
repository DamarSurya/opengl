#pragma once

#include "math/math.hpp"
#include "CameraInterface.hpp"

namespace rona {
class CameraOrbital : public CameraInterface {
public:
  math::vector3 pos{};
  math::vector3 up{};
  math::vector3 target{};
  float radius{1};
  float yaw{90.0f};
  float pitch{45.0f};
  float zoomSpeed{0.5f};
  float sensitivity{0.1f};

  CameraOrbital() = default;
  CameraOrbital(float p_radius, const math::vector3& p_target, const math::vector3& p_up) {
    this->radius = p_radius;
    this->target = p_target;
    this->up = p_up;

  }

  auto Update() -> void;

  auto HandleRotation() -> void;
  auto GetViewMatrix() const noexcept -> math::matrix4;
};

} // namespace rona
