#include "Window.hpp"
#include <GLFW/glfw3.h>

#include "error/Exception.hpp"
#include "error/GLFW_Error.hpp"

#include "logger/Logger.hpp"

namespace rona {
class Window::Impl {
public:
  WindowConfig config;
  GLFWwindow* handle;
};

auto Window::Create(const WindowConfig& config) -> Window {
  return Window(config);
}

Window::~Window() {
  this->Destroy();
}
auto Window::Destroy() -> void {
  if (this->_impl == nullptr)
    return;
  Logger::Debug("Window::Destroy(): Destroying window...");
  glfwDestroyWindow(this->_impl->handle);
  _impl.reset();
  Logger::Debug("Window::Destroy(): Window Destroyed.");
}

auto Window::SetSwapInterval(int interval) const noexcept -> void { glfwSwapInterval(interval); }
auto Window::GetHandle() const noexcept -> void* { return static_cast<void*>(_impl->handle); }
auto Window::Title() const noexcept -> std::string { return _impl->config.title; }
auto Window::Width() const noexcept -> int { return _impl->config.width; }
auto Window::Height() const noexcept -> int { return _impl->config.height; }

Window::Window(Window&& rhs) {
  this->Destroy();
  this->_impl = std::move(rhs._impl);
}
auto Window::operator=(Window&& rhs) -> Window& {
  this->Destroy();
  this->_impl = std::move(rhs._impl);
  return *this;
}

Window::Window() {}
Window::Window(const WindowConfig& config) {

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, config.version_major);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, config.version_minor);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
  glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_ANY_PROFILE);

  GLFWwindow* window = glfwCreateWindow(config.width, config.height, config.title.c_str(), NULL, NULL);
  if (window == NULL)
    throw Exception(GetGLFWError());

  this->_impl = std::make_unique<Impl>();
  this->_impl->config = config;
  this->_impl->handle = window;
};

auto CreateWindow(const WindowConfig& config) -> Window {
  return Window::Create(config);
}
} // namespace rona
