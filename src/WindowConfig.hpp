#pragma once
#include <string>

namespace rona {
class WindowConfig {
public:
  std::string title;
  int width{0};
  int height{0};
  int version_major{0};
  int version_minor{0};

  WindowConfig() = default;
  
  
};
}
