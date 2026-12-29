#include "Event.hpp"
#include "EventDispatcher.hpp"
#include "core/Window.hpp"
namespace rona {

static auto TranslateGLFWAction(int action) noexcept -> KeyState;

auto Event::Instance() -> Event& {
  static auto obj = Event();
  return obj;
}
auto Event::Init(const Window* window) -> void {
  auto window_handle = static_cast<GLFWwindow*>(window->GetHandle());
  glfwGetCursorPos(window_handle, &this->_mouse_pos.x, &this->_mouse_pos.y);
  

  Logger::Debug("Event::Init(): Setting key callback.");
  glfwSetKeyCallback(window_handle, OnKey);

  Logger::Debug("Event::Init(): Setting cursor pos callback.");
  glfwSetCursorPosCallback(window_handle, OnCursorPos);

  Logger::Debug("Event::Init(): Setting mouse button callback.");
  glfwSetMouseButtonCallback(window_handle, OnMouseButton);

  Logger::Debug("Event::Init(): Setting scroll callback.");
  glfwSetScrollCallback(window_handle, OnScroll);

  this->_was_init = true;
}
auto Event::PollEvents() -> void {
  for (auto& [id, key] : this->_keys) {
    key.state = (key.state == KeyState::Pressed) ? KeyState::Down : (key.state == KeyState::Relased) ? KeyState::Up
                                                                                                     : key.state;
  }
  for (auto& [id, button] : this->_buttons) {
    button.state = (button.state == KeyState::Pressed) ? KeyState::Down : (button.state == KeyState::Relased) ? KeyState::Up : button.state;
  }
  this->_mouse_pos.xrel = 0.0;
  this->_mouse_pos.yrel = 0.0;
  this->_mouse_scroll.xoffset = 0.0;
  this->_mouse_scroll.yoffset = 0.0;

  glfwPollEvents();
}

auto Event::WasInit() const noexcept -> bool {
  return this->_was_init;
}

auto Event::GetKey(int key) const noexcept -> KeyEvent {
  return this->_keys[key];
}
auto Event::IsKeyUp(int key) const noexcept -> bool {
  auto k = this->GetKey(key);
  return k.state == KeyState::Up || k.state == KeyState::Relased;
}
auto Event::IsKeyPressed(int key) const noexcept -> bool {
  return this->GetKey(key).state == KeyState::Pressed;
}
auto Event::IsKeyDown(int key) const noexcept -> bool {
  auto k = this->GetKey(key);
  return k.state == KeyState::Down || k.state == KeyState::Pressed;
}
auto Event::IsKeyRelesed(int key) const noexcept -> bool {
  return this->GetKey(key).state == KeyState::Relased;
}

auto Event::GetCursorPos() const noexcept -> CursorPosEvent {
  return this->_mouse_pos;
}

auto Event::GetButton(int button) const noexcept -> MouseButtonEvent {
  return this->_buttons[button];
}
auto Event::IsButtonUp(int button) const noexcept -> bool {
  auto b = this->GetButton(button);
  return b.state == KeyState::Up || b.state == KeyState::Relased;
}
auto Event::IsButtonPressed(int button) const noexcept -> bool {
  return this->GetButton(button).state == KeyState::Pressed;
}
auto Event::IsButtonDown(int button) const noexcept -> bool {
  auto b = this->GetButton(button);
  return b.state == KeyState::Down || b.state == KeyState::Pressed;
}
auto Event::IsButtonReleased(int button) const noexcept -> bool {
  return this->GetButton(button).state == KeyState::Relased;
}

auto Event::GetScroll() const noexcept -> ScrollEvent {
  return this->_mouse_scroll;
}

auto Event::OnKey(GLFWwindow*, int key, int scancode, int action, int mod) -> void {
  auto& e = Event::Instance();
  auto& k = e._keys[key];
  k.key = key;
  k.mod = mod;
  k.scancode = scancode;
  k.state = TranslateGLFWAction(action);
  EventDispatcher::Instance().Dispatch<rona::KeyEvent&>(k);
}
auto Event::OnCursorPos(GLFWwindow*, double x, double y) -> void {
  auto& e = GetEvent();
  auto& m = e._mouse_pos;
  m.xrel = m.x - x;
  m.yrel = m.y - y;
  m.x = x;
  m.y = y;
  EventDispatcher::Instance().Dispatch(e._mouse_pos);
}
auto Event::OnMouseButton(GLFWwindow*, int button, int action, int mods) -> void {
  auto& e = GetEvent();
  auto& b = e._buttons[button];
  b.button = button;
  b.mods = mods;
  b.state = TranslateGLFWAction(action);
  EventDispatcher::Instance().Dispatch(b);
}
auto Event::OnScroll(GLFWwindow*, double xoffset, double yoffset) -> void {
  auto& e = GetEvent();
  auto& scroll = e._mouse_scroll;
  scroll.xoffset = xoffset;
  scroll.yoffset = yoffset;
  EventDispatcher::Instance().Dispatch(scroll);
}

auto GetEvent() -> Event& { return Event::Instance(); }

static auto TranslateGLFWAction(int action) noexcept -> KeyState {
  switch (action) {
  case GLFW_PRESS:
    return KeyState::Pressed;
  case GLFW_RELEASE:
    return KeyState::Relased;
  case GLFW_REPEAT:
    return KeyState::Down;
  }
  return KeyState::Up;
}

} // namespace rona
