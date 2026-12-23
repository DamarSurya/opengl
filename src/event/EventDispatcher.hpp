#pragma once
#include <functional>
#include <memory>
#include <queue>

#include "EventInterface.hpp"
#include "types/Types.hpp"

namespace rona {
class EventDispatcher {
public:
  using ListenerID_t = ui32;
  static constexpr ListenerID_t INVALID_LISTENER_ID = ~ListenerID_t{0};

  template <typename T>
  class Listener {
  public:
    ListenerID_t id{INVALID_LISTENER_ID};

    Listener() = default;
    Listener(ListenerID_t p_id) : id(p_id) {}
    ~Listener();
    auto Destroy() -> void;

    Listener(const Listener&) = delete;
    auto operator=(const Listener&) -> Listener& = delete;
    Listener(Listener&& rhs);
    auto operator=(Listener&& rhs) -> Listener&;

  private:
  };

  class ListenerMap {
  public:
    std::unordered_map<ListenerID_t, std::function<void()>> listeners;
  };
  class EventEntry {
  public:
    std::type_index typeID;
    std::unique_ptr<EventInterface> event;

    EventEntry(std::type_index p_typeID) : typeID(p_typeID) {}
  };

  static auto Instance() -> EventDispatcher& {
    static auto obj = EventDispatcher();
    return obj;
  }

  template <typename T, typename F, typename... Args>
  auto On(F&& f, Args&&... args) -> Listener<T>;
  template <typename T>
  auto Dispatch(T&& e) -> void;
  template <typename T>
  auto RemoveListener(Listener<T>& listener) -> void;

  template <typename T>
  auto GetCurrentEvent() const noexcept -> const T*;
  auto IsBusy() const noexcept -> bool;

  auto Process() -> void;

  EventDispatcher(EventDispatcher&& ) = delete;
  EventDispatcher(const EventDispatcher& ) = delete;
  auto operator=(EventDispatcher&& ) = delete;
  auto operator=(const EventDispatcher& ) = delete;

private:
  friend class Engine;
  std::unordered_map<std::type_index, ListenerMap> _map;
  std::queue<EventEntry> _event_queue;
  EventInterface* _current_event{nullptr};
  ListenerID_t _counter{0};
  bool _is_busy{false};

  EventDispatcher() = default;
};
auto GetEventDispatcher() -> EventDispatcher&;

} // namespace rona

#include "EventDispatcher.inl"
