#include "CameraOrbital.hpp"
#include "event/Event.hpp"

#include "glm/gtc/matrix_transform.hpp"

namespace rona {

auto CameraOrbital::Update() -> void {
  this->HandleRotation();
}
auto CameraOrbital::HandleRotation() -> void {
 
  auto motion = GetEvent().GetCursorPos();

  this->yaw += motion.xrel * this->sensitivity;
  this->pitch += -motion.yrel * this->sensitivity;

  this->pitch = glm::clamp(this->pitch, -89.0f, 89.0f);

  float ry = glm::radians(yaw);
  float rp = glm::radians(pitch);

  glm::vec3 direction;
  direction.x = glm::cos(ry) * glm::cos(rp);
  direction.y = glm::sin(rp);
  direction.z = glm::sin(ry) * glm::cos(rp);

  this->pos = this->target + direction * this->radius;
}

auto CameraOrbital::GetViewMatrix() const noexcept -> glm::mat4 { return glm::lookAtRH(this->pos, this->target, this->up); }

} // namespace rona
