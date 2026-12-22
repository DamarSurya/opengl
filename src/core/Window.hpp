#pragma once
#include "WindowConfig.hpp"
#include <memory>

namespace rona {
class Window {
private:
  friend class Engine;
  class Impl;

public:
  [[nodiscard]]
  static auto Create(const WindowConfig& config) -> Window;

  ~Window();
  auto Destroy() -> void;
  auto SetSwapInterval(int interval) const noexcept -> void;
  
  auto GetHandle() const noexcept -> void*;
  auto Title() const noexcept -> std::string;
  auto Width() const noexcept -> int;
  auto Height() const noexcept -> int;

  Window(const Window& ) = delete;
  auto operator=(const Window& ) -> Window& = delete;
  Window(Window&& rhs);
  auto operator=(Window&& rhs) -> Window&;

private:
  std::unique_ptr<Impl> _impl{nullptr};

  Window();
  Window(const WindowConfig& config);
};

[[nodiscard]]
auto CreateWindow(const WindowConfig& config) -> Window;
} // namespace rona
