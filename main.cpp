#include <iostream>

#include "Engine.hpp"

#include "event/EventDispatcher.hpp"

class World : public rona::SceneInterface {
public:
  World() = default;
  auto InitScene() -> void override {}
  auto Update(double dt) noexcept -> void override {
    static auto t = rona::GetTime();
    
    if (rona::GetTime() - t > 1.0) {
      Logger::Debug("FPS: {}, deltatime: {}.", rona::GetFPS(), rona::GetFrameTime());
      t = rona::GetTime();
    }
  }
  auto Render() noexcept -> void override {
    
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0, 0, 0, 1);
    
  }
};

struct TimerEvent : public rona::EventInterface {
  
};

auto main(int argc, char** argv) -> int {
  spdlog::set_level(spdlog::level::debug);

  rona::WindowConfig config;
  config.title = "window";
  config.width = 400;
  config.height = 400;
  config.version_major = 3;
  config.version_minor = 3;

  auto& dispatcher = rona::EventDispatcher::Instance();

  auto listener = dispatcher.On<TimerEvent>([](const auto& e){
      Logger::Info("On event callback.");
      });

  dispatcher.Dispatch(TimerEvent());

  dispatcher.Process();


  return 0;
  try {
    auto engine = rona::CreateEngine(config);
    engine.GetWindow()->SetSwapInterval(0);
    engine.SetFPSLimit(180);

    auto main_scene = rona::CreateScene<World>();

    engine.SetScene(main_scene);
    engine.Run();

  } catch (const std::exception& e) {
    Logger::Critical(e.what());
  }

  return 0;
}
