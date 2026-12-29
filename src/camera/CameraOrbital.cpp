#include "CameraOrbital.hpp"
#include "event/Event.hpp"

#include "math/math/matrix_transform.hpp"

#include "logger/Logger.hpp"

namespace rona {

auto CameraOrbital::Update() -> void {
  this->HandleRotation();
}
auto CameraOrbital::HandleRotation() -> void {
 
  auto motion = GetEvent().GetCursorPos();
  auto scroll = GetEvent().GetScroll();

  this->radius -= scroll.yoffset * zoomSpeed;
  this->radius = math::clamp(this->radius, 1.0f, 1000.0f);

  this->yaw += motion.xrel * this->sensitivity;
  this->pitch += -motion.yrel * this->sensitivity;

  this->pitch = math::clamp(this->pitch, -89.0f, 89.0f);

  float ry = math::radians(yaw);
  float rp = math::radians(pitch);

  math::vector3 direction;
  direction.x = math::cos(ry) * math::cos(rp);
  direction.y = math::sin(rp);
  direction.z = math::sin(ry) * math::cos(rp);

  this->pos = this->target + direction * this->radius;
}

auto CameraOrbital::GetViewMatrix() const noexcept -> math::matrix4 { return math::lookAtRH(this->pos, this->target, this->up); }

} // namespace rona
