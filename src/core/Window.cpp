#include "Window.hpp"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "error/Exception.hpp"

#include "logger/Logger.hpp"

namespace rona {
class Window::Impl {
public:
  WindowConfig config;
  SDL_Window* handle{nullptr};
};

auto Window::Create(const WindowConfig& config) -> Window {
  return Window(config);
}

Window::~Window() {
  Destroy();
}
auto Window::SwapBuffers() const noexcept -> void {
  SDL_GL_SwapWindow(_impl->handle);
}

auto Window::GetWindowHandle() const noexcept -> WindowHandle { return static_cast<WindowHandle>(_impl->handle); }
auto Window::GetWidth() const noexcept -> int { return _impl->config.width; }
auto Window::GetHeight() const noexcept -> int { return _impl->config.height; }

Window::Window(Window&& rhs) {
  Destroy();
  _impl = std::move(rhs._impl);
}
Window& Window::operator=(Window&& rhs) {
  Destroy();
  _impl = std::move(rhs._impl);
  return *this;
}

auto Window::Destroy() -> void {
  if (_impl == nullptr)
    return;
  Logger::Debug("Window: Destroying window...");
  SDL_DestroyWindow(_impl->handle);
  _impl.reset();
  Logger::Debug("Window::Destroy(): Destroying complete.");
}

Window::Window(const WindowConfig& config) {
  Logger::Debug("Window: Creating window. {}x{}.", config.width, config.height);
  _impl = std::make_unique<Window::Impl>();

  if (!SDL_WasInit(SDL_INIT_VIDEO))
    throw Exception("SDL was not initialized.");
  SDL_Window* window = SDL_CreateWindow(config.title.c_str(), config.width, config.height, SDL_WINDOW_OPENGL);
  if (window == NULL)
    throw Exception(SDL_GetError());

  _impl->handle = window;

  Logger::Debug("Window: Creating window complete.");
}
Window::Window() {}

auto CreateWindow(const WindowConfig& config) -> Window { return Window::Create(config); }

} // namespace rona
