#include "Event.hpp"
#include "core/Window.hpp"
#include "EventDispatcher.hpp"
namespace rona {

auto Event::Instance() -> Event& {
  static auto obj = Event();
  return obj;
}
auto Event::Init(const Window* window) -> void {
  auto window_handle = static_cast<GLFWwindow*>(window->GetHandle());

  Logger::Debug("Event::Init(): Setting key callback.");
  glfwSetKeyCallback(window_handle, OnKey);

  Logger::Debug("Event::Init(): Setting cursor pos callback.");
  glfwSetCursorPosCallback(window_handle, OnCursorPos);

  this->_was_init = true;
}
auto Event::PollEvents() -> void {
  for (auto& [id, key] : this->_keys) {
    key.state = (key.state == KeyState::Pressed) ? KeyState::Down : (key.state == KeyState::Relased) ? KeyState::Up : key.state;
  }
  glfwPollEvents();

}

auto Event::WasInit() const noexcept -> bool {
  return _was_init;
}

auto Event::OnKey(GLFWwindow* window, int key, int scancode, int action, int mod) -> void {
  auto& e = Event::Instance();
  auto& k = e._keys[key];
  k.key = key;
  k.mod = mod;
  k.scancode = scancode;
  k.state = (action == GLFW_PRESS) ? KeyState::Pressed : (action == GLFW_RELEASE) ? KeyState::Relased : (action == GLFW_REPEAT) ? KeyState::Down : KeyState::Up;
  EventDispatcher::Instance().Dispatch<rona::KeyEvent&>(k);
}
auto Event::OnCursorPos(GLFWwindow* window, double x, double y) -> void {
  auto& e = GetEvent(); 
  e._mouse_pos.x = x;
  e._mouse_pos.y = y;
  EventDispatcher::Instance().Dispatch(e._mouse_pos);
}

auto GetEvent() -> Event& { return Event::Instance(); }
} // namespace rona
