#include "Engine.hpp"

#include "glad/glad.h"
#include <SDL3/SDL.h>

#include "error/Exception.hpp"
#include "logger/Logger.hpp"

#include "context/Context.hpp"
#include "core/Window.hpp"

#include "event/Event.hpp"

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
auto Engine::Run() -> void {
  auto& e = EventManager::Instance();
  auto& window = _impl->window;

  auto eventTypeListener = EventBus::On<EventType>([this](const auto& e) {
    if (e.type == EventTypeEnum::QUIT)
      _killed = true;
  });
  while (!_killed) {
    e.PollEvent();

    ::glClear(GL_COLOR_BUFFER_BIT);
    ::glClearColor(0, 0, 0, 1);

    window.SwapBuffers();
  }
}

auto Engine::Create(const WindowConfig& window_config, const ContextConfig& context_config) -> Engine {
  return Engine(window_config, context_config);
}
Engine::Engine(const WindowConfig& window_config, const ContextConfig& context_config) {
  Logger::Debug("Engine: Creating engine...");

  if (!SDL_Init(SDL_INIT_VIDEO))
    throw Exception(SDL_GetError());

  _impl = std::make_unique<EngineImpl>();

  try {
    auto window = CreateWindow(window_config);
    _impl->window = std::move(window);
  } catch (const std::exception& e) {
    SDL_Quit();
  }
  try {
    auto context = CreateContext(&_impl->window, context_config);
    _impl->context = std::move(context);
  } catch (const std::exception& e) {
    _impl->window.Destroy();
    SDL_Quit();
  }

  auto window_handle = static_cast<SDL_Window*>(_impl->window.GetWindowHandle());
  auto context_handle = static_cast<SDL_GLContext>(_impl->context.GetContextHandle());
  Logger::Debug("Engine: Make current.");
  if (!SDL_GL_MakeCurrent(window_handle, context_handle)) {
    _impl.reset();
    SDL_Quit();
    throw Exception(SDL_GetError());
  }

  if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
    _impl.reset();
    SDL_Quit();
    throw Exception("Engine: Failed to load GL loader.");
  }

  glViewport(0, 0, window_config.width, window_config.height);


  Logger::Debug("Engine: Engine created.");
}

auto CreateEngine(const WindowConfig& window_config, const ContextConfig& context_config) -> Engine {
  return Engine::Create(window_config, context_config);
}

} // namespace rona
