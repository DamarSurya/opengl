#pragma once
#include <memory>
#include <functional>
#include <queue>

#include "types/Types.hpp"
#include "EventInterface.hpp"

namespace rona {
class EventDispatcher {
public:
  using ListenerID_t = ui32;
  static constexpr ListenerID_t INVALID_LISTENER_ID = ~ListenerID_t{0};

  template <typename Event>
  class Listener {
  public:
    ListenerID_t id{INVALID_LISTENER_ID};

    Listener() = default;
    Listener(ListenerID_t p_id) : id(p_id) {}
    ~Listener();
    auto Destroy() -> void;
  private:
  };
  class Map {
  public:
    std::unordered_map<ListenerID_t, std::function<void(const EventInterface*)>> listeners;
  };
  
  [[nodiscard]]
  static auto Instance() -> EventDispatcher& { 
    static auto obj = EventDispatcher();
    return obj;
  }

  template <typename Event>
  auto On(std::function<void(const Event& e)> cb) -> std::shared_ptr<Listener<Event>>;
  template <typename Event>
  auto Dispatch(Event e) -> void;
  template <typename Event>
  auto RemoveListener(Listener<Event>& listener) -> void;

  auto IsBusy() const noexcept -> bool;

  auto Process() -> void;
private:
  friend class Engine;
  std::unordered_map<std::type_index, Map> _map;
  std::queue<std::pair<std::type_index, EventInterface>> _event_queue;
  ListenerID_t _counter{0};
  bool _is_busy{false};


  EventDispatcher() = default;
  
};
}

#include "EventDispatcher.inl"
