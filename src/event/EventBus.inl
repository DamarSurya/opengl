#include "EventBus.hpp"
#include "logger/Logger.hpp"

namespace rona {
inline EventListenerID::Type EventBus::id_counter{};

template <typename T>
  requires std::is_base_of_v<EventInterface, T>
inline auto EventBus::On(Callback<T> cb) -> std::shared_ptr<EventListener<T>> {
  auto& map = GetMap<T>();
  auto id = EventListenerID(id_counter++);

  Logger::Debug("EventBus::On(): Inserting new listener. id: {}", id.value);
  map.emplace(id.value, std::move(cb));

  return std::make_shared<EventListener<T>>(id);
}
template <typename T>
  requires std::is_base_of_v<EventInterface, T>
inline auto EventBus::Emit(const T& e) -> void {
  auto& map = GetMap<T>();
  Logger::Debug("EventBus::Emit(): Emitting event.");
  for (const auto& cb : map) {
    cb.second(e);
  }
}
template <typename T>
  requires std::is_base_of_v<EventInterface, T>
inline auto EventBus::Remove(std::shared_ptr<EventListener<T>> listener) -> bool {
  auto& map = GetMap<T>();
  auto it = map.find(listener->id.value);
  if (it == map.end())
    return false;
  Logger::Debug("EventBus::Remove(): Removing event listener. id: {}", it->first);
  map.erase(it);
  return true;
}
template <typename T>
  requires std::is_base_of_v<EventInterface, T>
inline auto EventBus::Remove(EventListener<T>& listener) -> bool {
   auto& map = GetMap<T>();
  auto it = map.find(listener.id.value);
  if (it == map.end())
    return false;
  Logger::Debug("EventBus::Remove(): Removing event listener. id: {}", it->first);
  map.erase(it);
  return true; 
}

template <typename T>
inline auto EventBus::GetMap() -> ListenerMap<T>& {
  static auto map = ListenerMap<T>();
  return map;
}
} // namespace rona
