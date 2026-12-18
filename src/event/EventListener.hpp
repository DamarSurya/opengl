#pragma once
#include "EventInterface.hpp"
#include "types/Types.hpp"
#include "types/ID_Type.hpp"

namespace rona {

class ID_Tag_EventListenerID;
using EventListenerID = ID_Type<ui32, ID_Tag_EventListenerID>;
constexpr auto INVALID_EVENT_LISTENER_ID = ~EventListenerID::Type{0};

template <typename T>
class EventListener {
public:
  static_assert(std::is_base_of_v<EventInterface, T>);
  EventListenerID id = EventListenerID(INVALID_EVENT_LISTENER_ID);

  EventListener(EventListenerID p_id) : id(p_id) {}
  ~EventListener();

  EventListener(EventListener<T>&& ) = default;
  EventListener(const EventListener<T>& ) = delete;
  auto operator=(EventListener<T>&& ) -> EventListener& = default;
  auto operator=(const EventListener<T>& ) -> EventListener& = delete;
};
} // namespace rona
