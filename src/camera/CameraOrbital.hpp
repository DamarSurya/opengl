#pragma once

#include "math/math.hpp"
#include "CameraInterface.hpp"

namespace rona {
class CameraOrbital : public CameraInterface {
public:
  Frustum frustum;
  float radius{1};
  math::vector3 target{};
  math::vector3 up{};
  math::vector3 pos{};
  float yaw{90.0f};
  float pitch{45.0f};
  float zoomSpeed{0.5f};
  float sensitivity{0.1f};
  
  math::matrix4 view;

  CameraOrbital() = default;
  CameraOrbital(const Frustum& p_frustum, float p_radius, const math::vector3& p_target, const math::vector3& p_up) : frustum(p_frustum), radius(p_radius), target(p_target), up(p_up) {}

  auto Update() -> void;
  auto HandleRotation() -> void;
  auto Calculate() -> void;
  

  auto GetViewPosition() const noexcept -> math::vector3 override;
  auto GetViewMatrix() const noexcept -> math::matrix4 override;
  auto GetFrustum() const noexcept -> const Frustum& override;

};

} // namespace rona
