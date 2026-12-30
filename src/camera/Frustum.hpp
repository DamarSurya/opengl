#pragma once
#include "math/matrix4x4.hpp"

namespace rona {
class Frustum {
public:
  math::matrix4 projection;
  float fov;
  float aspect;
  float near;
  float far;

  Frustum() = default;
  Frustum(float p_fov, float p_aspect, float p_near, float p_far) : fov(p_fov), aspect(p_aspect), near(p_near), far(p_far) {};
  auto Calculate() noexcept -> void;
  auto GetProjection() const noexcept -> math::matrix4;
};
} // namespace rona
