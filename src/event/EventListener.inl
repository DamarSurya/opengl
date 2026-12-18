#include "EventListener.hpp"
#include "EventBus.hpp"
#include "logger/Logger.hpp"

namespace rona {

template <typename T>
EventListener<T>::~EventListener() {
  EventBus::Remove(*this);
}
} // namespace rona
