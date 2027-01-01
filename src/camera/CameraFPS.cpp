#include "CameraFPS.hpp"
#include "math/math/matrix_transform.hpp"
#include "event/Event.hpp"

namespace rona {
auto CameraFPS::Update() -> void {
  auto& e = GetEvent();
  if (e.IsKeyDown(GLFW_KEY_W)) {
    position += math::normalize(target) * speed;
  }
  if (e.IsKeyDown(GLFW_KEY_S)) {
    position -= math::normalize(target) * speed;
  }
  if (e.IsKeyDown(GLFW_KEY_D)) {
    position += math::normalize(math::cross(target, up)) * speed;
  }
  if (e.IsKeyDown(GLFW_KEY_A)) {
    position -= math::normalize(math::cross(target, up)) * speed;
  }

  auto m = e.GetCursorPos();
  
  yaw += m.xrel * sensitivity;
  pitch += m.yrel * sensitivity;

  pitch = math::clamp(pitch, -89.0f, 89.0f);

  float ry = math::radians(yaw);
  float rp = math::radians(pitch);
  
  math::vector3 direction;
  direction.x = math::sin(ry) * math::cos(rp);
  direction.y = math::sin(rp);
  direction.z = math::cos(ry) * math::cos(rp);

  target = math::normalize(direction);
}
auto CameraFPS::Calculate() -> void {
  view = math::lookAtRH(position, position + target, up);
  frustum.Calculate();
}

auto CameraFPS::GetViewPosition() const noexcept -> math::vector3 {
  return position;
}
auto CameraFPS::GetViewMatrix() const noexcept -> math::matrix4 {
  return view;
}
auto CameraFPS::GetFrustum() const noexcept -> const Frustum & {
  return frustum;
}

} // namespace rona
