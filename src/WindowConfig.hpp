#pragma once
#include <vector>
#include <string>

namespace rona {
class WindowConfig {
public:
  std::string title;
  int width{0};
  int height{0};
  int version_major{0};
  int version_minor{0};
  std::vector<std::pair<int, int>> hints;


  WindowConfig() = default;
  
  auto SetHint(int hint, int value) -> void {
    hints.emplace_back(std::pair<int, int>(hint, value));
  }
};
}
