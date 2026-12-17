#include "Engine.hpp"

#include "glad/glad.h"
#include <SDL3/SDL.h>

#include "error/Exception.hpp"
#include "logger/Logger.hpp"

#include "context/Context.hpp"
#include "core/Window.hpp"


namespace rona {
class Engine::EngineImpl {
public:
  Window window;
  Context context;
};

Engine::~Engine() {
  Destroy();
}
auto Engine::Destroy() -> void {
  if (_impl == nullptr)
    return;
  Logger::Debug("Engine: Destroying engine...");
  _impl.reset();
  SDL_Quit();
  Logger::Debug("Engine: Destroying complete.");
}

auto Engine::Create(const WindowConfig& window_config, const ContextConfig& context_config) -> Engine {
  return Engine(window_config, context_config);
}
Engine::Engine(const WindowConfig& window_config, const ContextConfig& context_config) {
  Logger::Debug("Engine: Creating engine...");

  if (!SDL_Init(SDL_INIT_VIDEO))
    throw Exception(SDL_GetError());

  auto window = CreateWindow(window_config);
  auto context = CreateContext(&window, context_config);

  auto window_handle = static_cast<SDL_Window*>(window.GetWindowHandle());
  auto context_handle = static_cast<SDL_GLContext>(context.GetContextHandle());

  Logger::Debug("Engine: Make current.");
  if (!SDL_GL_MakeCurrent(window_handle, context_handle))
    throw Exception(SDL_GetError());

  if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    throw Exception("Engine: Failed to load GL loader.");

  glViewport(0, 0, window_config.width, window_config.height);

  _impl = std::make_unique<EngineImpl>();
  _impl->window = std::move(window);
  _impl->context = std::move(context);

  Logger::Debug("Engine: Engine created.");
}

auto CreateEngine(const WindowConfig& window_config, const ContextConfig& context_config) -> Engine {
  return Engine::Create(window_config, context_config);
}

} // namespace rona
