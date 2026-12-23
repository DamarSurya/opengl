#pragma once
#include "EventInterface.hpp"
namespace rona {
enum class KeyState : int{
  Up,
  Pressed,
  Down,
  Relased
};

class KeyEvent : public EventInterface {
public:
  int key{0};
  int scancode{0};
  KeyState state{KeyState::Up};
  int mod{0};


  KeyEvent() = default;
  KeyEvent(int p_key, int p_scancode, KeyState p_state, int p_mod) : key(p_key), scancode(p_scancode), state(p_state), mod(p_mod) {}
};
} // namespace rona
