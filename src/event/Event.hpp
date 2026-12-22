#pragma once
#include <array>
#include <unordered_map>

#include "GLFW/glfw3.h"

namespace rona {

enum class KeyState {
  Up,
  Pressed,
  Down,
  Relased
};

class Event {
public:

  static auto Instance() -> Event&;
  
  auto Init() -> void;
  auto PollEvents() -> void;
  
  static auto OnKey(GLFWwindow* window, int key, int scancode, int action, int mod) -> void;
  
private:
  std::unordered_map<int, KeyState> _keys;

};
} // namespace rona
