#pragma once
#include <array>
#include <unordered_map>

#include <GLFW/glfw3.h>
#include "KeyEvent.hpp"
#include "MousePosEvent.hpp"

namespace rona {
class Window;

class Event {
public:

  static auto Instance() -> Event&;
  
  auto Init(const Window* window) -> void;
  auto PollEvents() -> void;
  
  auto WasInit() const noexcept -> bool;
  
  Event(Event&& ) = delete;
  Event(const Event& ) = delete;
  auto operator=(Event&& ) = delete;
  auto operator=(const Event& ) = delete;
private:
  std::unordered_map<int, KeyEvent> _keys;
  MousePosEvent _mouse_pos;
  bool _was_init{false};

  Event() = default;

  static auto OnKey(GLFWwindow* window, int key, int scancode, int action, int mod) -> void;
  static auto OnCursorPos(GLFWwindow* window, double x, double y) -> void;


};
auto GetEvent() -> Event&;
} // namespace rona
