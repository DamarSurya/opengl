#pragma once
#include <glm/mat4x4.hpp>

namespace rona {
class Frustum {
public:
  float fov;
  float aspect;
  float near;
  float far;

  Frustum() = default;
  Frustum(float p_fov, float p_aspect, float p_near, float p_far) : fov(p_fov), aspect(p_aspect), near(p_near), far(p_far) {};
};
} // namespace rona
