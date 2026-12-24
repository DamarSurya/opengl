#pragma once
#include "EventInterface.hpp"

namespace rona {
class ScrollEvent : public EventInterface {
public:
  double xoffset{0};
  double yoffset{0};

  ScrollEvent() = default;
  ScrollEvent(double p_xoffset, double p_yoffset) : xoffset(p_xoffset), yoffset(p_yoffset) {}

};
}
