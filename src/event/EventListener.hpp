#pragma once
#include "EventInterface.hpp"
#include "types/Types.hpp"
#include "types/ID_Type.hpp"

namespace rona {

class ID_Tag_EventListenerID;
using EventListenerID = ID_Type<ui32, ID_Tag_EventListenerID>;


template <typename T>
class EventListener {
public:
  static_assert(std::is_base_of_v<EventInterface, T>);
  EventListenerID id;

  EventListener(EventListenerID p_id) : id(p_id) {}
  ~EventListener();
};
} // namespace rona
