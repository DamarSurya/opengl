#pragma once
#include "EventListener.hpp"
#include <functional>
#include <memory>
#include <unordered_map>

namespace rona {
class EventBus {
public:
  template <typename T>
  using Callback = std::function<void(const T&)>;
  template <typename T>
  using ListenerMap = std::unordered_map<EventListenerID::Type, std::function<void(const T&)>>;


 
  template <typename T>
    requires std::is_base_of_v<EventInterface, T>
  static auto On(Callback<T> cb) -> std::shared_ptr<EventListener<T>>;
  template <typename T>
    requires std::is_base_of_v<EventInterface, T>
  static auto Emit(const T& e) -> void;
  template <typename T>
    requires std::is_base_of_v<EventInterface, T>
  static auto Remove(std::shared_ptr<EventListener<T>> listener) -> bool;
  template <typename T>
    requires std::is_base_of_v<EventInterface, T>
  static auto Remove(EventListener<T>& listener) -> bool;
  


private:
  static EventListenerID::Type id_counter;

  template <typename T>
  static auto GetMap() -> ListenerMap<T>&;
  
};
} // namespace rona
#include "EventBus.inl"
#include "EventListener.inl"
