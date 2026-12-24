#pragma once
#include "EventInterface.hpp"

namespace rona {
class CursorPosEvent : public EventInterface {
public:
  double x{0};
  double y{0};

  CursorPosEvent() = default;
  CursorPosEvent(double p_x, double p_y) : x(p_x), y(p_y) {}
};
} // namespace rona
