#pragma once
#include <unordered_map>
#include "EventType.hpp"
#include "KeyEvent.hpp"

namespace rona {
class EventManager {
public:
  std::unordered_map<Key, KeyEvent> keys;
  
  [[nodiscard]]
  static auto Instance() -> EventManager&;

  auto PollEvent() -> void;
  
  EventManager(EventManager&& ) = delete;
  EventManager(const EventManager& ) = delete;
  auto operator=(EventManager&& ) -> EventManager& = delete;
  auto operator=(const EventManager& ) -> EventManager& = delete;

private:

  EventManager();
};

auto TranslateEventTypeToStr(EventTypeEnum type) -> const char*;
} // namespace rona
