#include "Context.hpp"
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>

#include "core/Window.hpp"
#include "error/Exception.hpp"
#include "logger/Logger.hpp"



namespace rona {
class Context::Impl {
public:
  ContextConfig config;
  SDL_GLContext context;
};



static auto ContextProfileToSDL(ContextProfile profile) -> SDL_GLProfile {
   switch (profile) {
  case ContextProfile::Compatibility:
    return SDL_GL_CONTEXT_PROFILE_COMPATIBILITY;
  case ContextProfile::Core:
    return SDL_GL_CONTEXT_PROFILE_CORE;
  case ContextProfile::ES:
    return SDL_GL_CONTEXT_PROFILE_ES;
  default:
    return 0;
  }

}

auto Context::Create(Window* window, const ContextConfig& config) -> Context {
  return Context(window, config);
}

Context::~Context() {
  Destroy();
}
auto Context::Destroy() -> void {
  if (_impl == nullptr) return;
  Logger::Debug("Context::Destroy(): Destroying context...");
  SDL_GL_DestroyContext(_impl->context);
  _impl.reset();
  Logger::Debug("Context::Destroy(): Complete.");
}


Context::Context(Context&& rhs) {
  Destroy();
  _impl = std::move(rhs._impl);
}
Context& Context::operator=(Context&& rhs) {
  Destroy();
  _impl = std::move(rhs._impl);
  return *this;
}

auto Context::GetContextHandle() const noexcept -> ContextHandle { return static_cast<ContextHandle>(_impl->context); }

Context::Context(Window* window, const ContextConfig& config) {
  Logger::Debug("Context: Creating context. {}.{}, {}. (Version, Profile)", config.version_major, config.version_minor, ContextProfileToStr(config.profile));

  if (!SDL_WasInit(SDL_INIT_VIDEO)) throw Exception("SDL was not initialized.");

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, config.version_major);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, config.version_minor);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, ContextProfileToSDL(config.profile));
  
  SDL_GLContext context = SDL_GL_CreateContext(static_cast<SDL_Window*>(window->GetWindowHandle()));
  if (context == NULL) throw Exception(SDL_GetError());

  _impl = std::make_unique<Impl>();
  _impl->config = config;
  _impl->context = context;
  
  Logger::Debug("Context: Creating complete.");
}
Context::Context() {}

auto CreateContext(Window* window, const ContextConfig& config) -> Context {
  return Context::Create(window, config);
}
auto ContextProfileToStr(ContextProfile profile) noexcept -> const char* {
  switch (profile) {
  case ContextProfile::Compatibility:
    return "Compatibility";
  case ContextProfile::Core:
    return "Core";
  case ContextProfile::ES:
    return "ES";
  default:
    return "Unknown";
  }
}
} // namespace rona
