#include "EventDispatcher.hpp"
#include <type_traits>
#include <typeindex>

#include "logger/Logger.hpp"

namespace rona {

template <typename T>
inline EventDispatcher::Listener<T>::~Listener() {
  this->Destroy();
}
template <typename T>
inline auto EventDispatcher::Listener<T>::Destroy() -> void {
  if (this->id == INVALID_LISTENER_ID)
    return;
  EventDispatcher::Instance().RemoveListener(*this);
}

template <typename T>
inline EventDispatcher::Listener<T>::Listener(Listener<T>&& rhs) {
  this->Destroy();
  this->id = std::exchange(rhs.id, INVALID_LISTENER_ID);
}
template <typename T>
inline auto EventDispatcher::Listener<T>::operator=(Listener&& rhs) -> Listener& {
  this->Destroy();
  this->id = std::exchange(rhs.id, INVALID_LISTENER_ID);
  return *this;
}

template <typename T, typename F, typename... Args>
inline auto EventDispatcher::On(F&& f, Args&&... args) -> Listener<T> {
  static_assert(std::is_base_of_v<EventInterface, T>);
  static std::type_index typeID = typeid(T);
  if (this->IsBusy())
    return Listener<T>();
  Logger::Debug("EventDispatcher::On(): Registering listener...");

  auto it = this->_map.find(typeID);
  if (it == this->_map.end()) {
    this->_map.emplace(typeID, ListenerMap());
  }

  ListenerID_t id = this->_counter++;
  this->_map[typeID].listeners.emplace(id, [f = std::move(std::forward<F>(f)), ... args = std::move(std::forward<Args>(args))]() {
    f(std::forward<Args>(args)...);
  });

  Logger::Debug("EventDispatcher::On(): New listener registered. id: {}.", id);
  return Listener<T>(id);
}

template <typename T>
inline auto EventDispatcher::Dispatch(T&& e) -> void {
  using Base = std::remove_cvref_t<T>;
  static const std::type_index typeID = typeid(Base);
  static_assert(std::is_base_of_v<EventInterface, Base>, "T has to be derive of EventInterface");
  if (this->IsBusy())
    return;
  auto ptr = std::make_unique<Base>(std::forward<T>(e));
  auto& obj = this->_event_queue.emplace(EventEntry(typeID));
  obj.event = std::move(ptr);
}

template <typename Event>
inline auto EventDispatcher::RemoveListener(Listener<Event>& listener) -> void {
  static const std::type_index typeID = typeid(Event);
  if (this->IsBusy())
    return;
  if (listener.id == INVALID_LISTENER_ID)
    return;

  auto map_it = this->_map.find(typeID);
  if (map_it == this->_map.end())
    return;

  auto& listenerMap = map_it->second.listeners;
  auto listenerIt = listenerMap.find(listener.id);
  if (listenerIt == listenerMap.end())
    return;

  Logger::Debug("EventDispatcher::RemoveListener(): Removing event listener with id {}.", listener.id);
  listenerMap.erase(listenerIt);
  listener.id = INVALID_LISTENER_ID;
}

template <typename T>
inline auto EventDispatcher::GetCurrentEvent() const noexcept -> const T* { return static_cast<const T*>(_current_event); }
inline auto EventDispatcher::IsBusy() const noexcept -> bool { return this->_is_busy; }

inline auto EventDispatcher::Process() -> void {
  this->_is_busy = true;

  std::queue<EventEntry> event_queue;
  event_queue.swap(this->_event_queue);

  while (!event_queue.empty()) {
    auto e = std::move(event_queue.front());
    event_queue.pop();

    auto it = this->_map.find(e.typeID);
    if (it == this->_map.end() || it->second.listeners.empty()) {
      continue;
    }

    _current_event = e.event.get();
    for (const auto& [id, cb] : it->second.listeners) {
      cb();
    }

    _current_event = nullptr;
  }
  this->_is_busy = false;
}
inline auto GetEventDispatcher() -> EventDispatcher& { return EventDispatcher::Instance(); }

} // namespace rona
