#pragma once

#include "logger/Logger.hpp"

#include "WindowConfig.hpp"
#include "ContextConfig.hpp"

namespace rona {
class Engine {
  class EngineImpl;

public:
  static auto Create(const WindowConfig& window_config, const ContextConfig& context_config) -> Engine;

  ~Engine();
  auto Destroy() -> void;
  auto Run() -> void;

private:
  std::unique_ptr<EngineImpl> _impl;
  bool _killed{false};

  Engine() = default;
  Engine(const WindowConfig& window_config, const ContextConfig& context_config);

  

};

auto CreateEngine(const WindowConfig& window_config, const ContextConfig& context_config) -> Engine;
} // namespace rona
