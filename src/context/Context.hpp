#pragma once
#include <memory>
#include "ContextConfig.hpp"

namespace rona {
class Window;

class Context {
  class Impl;
public:
  using ContextHandle = void*;
  static auto Create(Window* window, const ContextConfig& config) -> Context;
  ~Context();

  auto Destroy() -> void;
  auto GetContextHandle() const noexcept -> ContextHandle;

  Context(Context&& );
  Context(const Context& ) = delete;
  Context& operator=(Context&& );
  Context& operator=(const Context& ) = delete;


private:
  friend class Engine;
  std::unique_ptr<Impl> _impl{nullptr};

  Context();
  Context(Window* window, const ContextConfig& config);
};

auto CreateContext(Window* window, const ContextConfig& config) -> Context;
auto ContextProfileToStr(ContextProfile profile) noexcept -> const char*;

} // namespace rona
