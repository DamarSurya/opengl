#pragma once
#include "EventInterface.hpp"

namespace rona {
class CursorPosEvent : public EventInterface {
public:
  double x{0};
  double y{0};
  double xrel{0};
  double yrel{0};

  CursorPosEvent() = default;
  CursorPosEvent(double p_x, double p_y, double p_xrel, double p_yrel) : x(p_x), y(p_y), xrel(p_xrel), yrel(p_yrel) {}
};
} // namespace rona
