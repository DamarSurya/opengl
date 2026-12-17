#pragma once
#include <unordered_map>
#include "KeyEvent.hpp"

namespace rona {
class EventManager {
public:
  std::unordered_map<Key, KeyEvent> keys;
  
  EventManager();
  auto PollEvent() -> void;
  auto EndProcess() -> void;


private:

};
} // namespace rona
