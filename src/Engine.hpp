#pragma once
#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include "logger/Logger.hpp"

#include "WindowConfig.hpp"

#include "core/Window.hpp"

#include "scene/SceneInterface.hpp"

namespace rona {
class Engine {
private:
  class Impl;

public:
  [[nodiscard]]
  static auto Create(const WindowConfig& window_config) -> Engine;

  ~Engine();
  auto Destroy() -> void;
  auto Run() -> void;

  auto GetWindow() const noexcept -> const Window*;

  Engine(const Engine& ) = delete;
  auto operator=(const Engine& ) = delete;
  Engine(Engine&& rhs);
  auto operator=(Engine&& rhs) -> Engine&;
private:
  std::unique_ptr<Impl> _impl{nullptr};
  int _fps{60};
  bool _killed{false};


  Engine() = default;
  Engine(const WindowConfig& window_config);
};
[[nodiscard]]
auto CreateEngine(const WindowConfig& window_config) -> Engine;
} // namespace rona
