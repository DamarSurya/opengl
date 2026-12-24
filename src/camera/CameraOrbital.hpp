#pragma once
#include <glm/glm.hpp>

#include "CameraInterface.hpp"

namespace rona {
class CameraOrbital : public CameraInterface {
public:
  glm::vec3 pos;
  glm::vec3 up;
  glm::vec3 target;
  float radius{0};
  float yaw{90.0f};
  float pitch{0};
  float sensitivity{0.1f};

  CameraOrbital() = default;

  auto Update() -> void;

  auto HandleRotation() -> void;
};

} // namespace rona
