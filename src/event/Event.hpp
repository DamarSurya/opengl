#pragma once
#include <array>
#include <unordered_map>

#include <GLFW/glfw3.h>
#include "KeyEvent.hpp"
#include "CursorPosEvent.hpp"
#include "MouseButtonEvent.hpp"
#include "ScrollEvent.hpp"

namespace rona {
class Window;

class Event {
public:

  static auto Instance() -> Event&;
  
  auto Init(const Window* window) -> void;
  auto PollEvents() -> void;

  auto WasInit() const noexcept -> bool;
  
  auto GetKey(int key) const noexcept -> KeyEvent;
  auto IsKeyUp(int key) const noexcept -> bool;
  auto IsKeyPressed(int key) const noexcept -> bool;
  auto IsKeyDown(int key) const noexcept -> bool;
  auto IsKeyRelesed(int key) const noexcept -> bool;

  auto GetCursorPos() const noexcept -> CursorPosEvent;

  auto GetButton(int button) const noexcept -> MouseButtonEvent;
  auto IsButtonUp(int button) const noexcept -> bool;
  auto IsButtonPressed(int button) const noexcept -> bool;
  auto IsButtonDown(int button) const noexcept -> bool;
  auto IsButtonReleased(int button) const noexcept -> bool;

  auto GetScroll() const noexcept -> ScrollEvent;

  
  Event(Event&& ) = delete;
  Event(const Event& ) = delete;
  auto operator=(Event&& ) = delete;
  auto operator=(const Event& ) = delete;
private:
  mutable std::unordered_map<int, KeyEvent> _keys;
  mutable std::unordered_map<int, MouseButtonEvent> _buttons;
  CursorPosEvent _mouse_pos;
  ScrollEvent _mouse_scroll;
  bool _was_init{false};

  Event() = default;

  static auto OnKey(GLFWwindow* window, int key, int scancode, int action, int mod) -> void;
  static auto OnCursorPos(GLFWwindow* window, double x, double y) -> void;
  static auto OnMouseButton(GLFWwindow* window, int button, int action, int mods) -> void;
  static auto OnScroll(GLFWwindow* window, double xoffset, double yoffset) -> void;


};
auto GetEvent() -> Event&;
} // namespace rona
