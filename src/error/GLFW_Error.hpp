#pragma once
#include <string>
#include <GLFW/glfw3.h>
namespace rona {
inline auto GetGLFWError() -> std::string {
  const char* desc;
  glfwGetError(&desc);
  return std::string(desc);
}
} // namespace rona
