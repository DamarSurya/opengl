#pragma once
#include <memory>

#include "WindowConfig.hpp"

namespace rona {
class Window {
  class Impl;
public:
  using WindowHandle = void*;

  static auto Create(const WindowConfig& config) -> Window;

  ~Window();

  auto Destroy() -> void;
  auto SwapBuffers() const noexcept -> void;

  auto GetWindowHandle() const noexcept -> WindowHandle;
  auto GetWidth() const noexcept -> int;
  auto GetHeight() const noexcept -> int;

  Window(Window&& rhs);
  Window(const Window& ) = delete;
  Window& operator=(Window&& ); 
  Window& operator=(const Window& ) = delete;

private:
  friend class Engine;
  std::unique_ptr<Impl> _impl{nullptr};
  
  Window(const WindowConfig& config);
  Window();
};
auto CreateWindow(const WindowConfig& config) -> Window;
} // namespace marga
