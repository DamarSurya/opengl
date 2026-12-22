#include "EventDispatcher.hpp"
#include <type_traits>
#include <typeindex>

#include "logger/Logger.hpp"

namespace rona {

template <typename Event>
inline EventDispatcher::Listener<Event>::~Listener() {
  this->Destroy();
}
template <typename Event>
inline auto EventDispatcher::Listener<Event>::Destroy() -> void {
  if (this->id == INVALID_LISTENER_ID) return;
  EventDispatcher::Instance().RemoveListener(*this);
}

template <typename Event>
inline auto EventDispatcher::On(std::function<void(const Event& e)> cb) -> std::shared_ptr<Listener<Event>> {
  static std::type_index typeID = typeid(Event);
  if (this->IsBusy()) return nullptr;
  Logger::Debug("EventDispatcher::On(): Registering listener...");
  
  auto it = this->_map.find(typeID);
  if (it == this->_map.end()) {
    this->_map.emplace(typeID, Map());
  }

  ListenerID_t id = this->_counter++;
  this->_map[typeID].listeners.emplace(id, [cb = std::move(cb)](const EventInterface* e) {
    cb(static_cast<const Event&>(*e));
  });

  return std::make_shared<Listener<Event>>(id);
}

template <typename Event>
inline auto EventDispatcher::Dispatch(Event e) -> void {
  auto cast = static_cast<EventInterface>(e);
  this->_event_queue.emplace(std::pair<std::type_index, EventInterface>{typeid(e), cast});


}
template <typename Event>
inline auto EventDispatcher::RemoveListener(Listener<Event>& listener) -> void {
  static const std::type_index typeID = typeid(Event);
  if (listener.id == INVALID_LISTENER_ID) return;

  auto map_it = this->_map.find(typeID);
  if (map_it == this->_map.end()) return;

  auto it = map_it->second.listeners.find(listener.id);
  if (it == map_it->second.listeners.end()) return;

  map_it->second.listeners.erase(it);
  listener.id = INVALID_LISTENER_ID;
}

inline auto EventDispatcher::IsBusy() const noexcept -> bool { return this->_is_busy; }


inline auto EventDispatcher::Process() -> void {
  this->_is_busy = true;
  
  std::queue<std::pair<std::type_index, EventInterface>> event_queue;
  this->_event_queue.swap(event_queue);

  while (!event_queue.empty()) {
    auto& e = event_queue.front();
    const auto typeID = e.first;
    
    auto it = this->_map.find(typeID);
    if (it == this->_map.end() || it->second.listeners.empty()) {
      event_queue.pop();
      continue;
    }

    for (const auto& [id, cb] : it->second.listeners) {
      cb(&e.second);
    }

    event_queue.pop();

  }

  this->_is_busy = false;
}

} // namespace rona
