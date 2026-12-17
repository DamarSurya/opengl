#pragma once
#include <string>


namespace rona {
class WindowConfig {
public:
  std::string title;
  int width{};
  int height{};

  constexpr WindowConfig() = default;
  constexpr WindowConfig(const std::string& p_title, int p_width, int p_height) : title(p_title), width(p_width), height(p_height) {}
};
} // namespace rona
