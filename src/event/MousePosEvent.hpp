#pragma once
#include "EventInterface.hpp"

namespace rona {
class MousePosEvent : public EventInterface {
public:
  double x{0};
  double y{0};

  MousePosEvent() = default;
  MousePosEvent(double p_x, double p_y) : x(p_x), y(p_y) {}
};
} // namespace rona
