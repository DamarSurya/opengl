#pragma once
#include "EventInterface.hpp"
#include "KeyEvent.hpp"
namespace rona {
class MouseButtonEvent : public EventInterface {
public:
  int button{0};
  KeyState state{0};
  int mods{0};

  MouseButtonEvent() = default;
  MouseButtonEvent(int p_button, KeyState p_state, int p_mods) : button(p_button), state(p_state), mods(p_mods) {}
};
}

