#include "CameraOrbital.hpp"
#include "event/Event.hpp"

namespace rona {

auto CameraOrbital::HandleRotation() -> void {
 
  auto motion = GetEvent().GetCursorPos();

  yaw += motion.xrel * sensitivity;
  pitch += -motion.yrel * sensitivity;

  pitch = glm::clamp(pitch, -89.0f, 89.0f);

  float ry = glm::radians(yaw);
  float rp = glm::radians(pitch);

  glm::vec3 vector;
  vector.x = glm::cos(ry);
  vector.z = glm::sin(ry);

  pos += vector;
}
} // namespace rona
