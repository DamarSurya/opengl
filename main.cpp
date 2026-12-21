#include <iostream>

#include "Engine.hpp"


class World : public rona::SceneInterface {
public:
  
  auto Update(double dt) noexcept -> void override {

  }
  auto Render() noexcept -> void override {}
};
auto main(int argc, char** argv) -> int {
  spdlog::set_level(spdlog::level::debug);


  rona::WindowConfig config;
  config.title = "window";
  config.width = 400;
  config.height = 400;
  config.version_major = 3;
  config.version_minor = 3;

  try {
    auto engine = rona::CreateEngine(config);

   auto main_scene = rona::CreateScene<World>();

    engine.Run();


  } catch (const std::exception& e) {
    Logger::Critical(e.what());
  }

  return 0;
}
