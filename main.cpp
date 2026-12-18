#include "Engine.hpp"

#include "event/Event.hpp"

#include "error/Exception.hpp"
#include "graphics/ShaderProgram.hpp"

auto main(int argc, char** argv) -> int {
  rona::Logger::SetLevel(rona::Logger::debug);

  auto listener = rona::EventBus::On<rona::EventType>([](const auto& e) {
    rona::Logger::Debug("EvenType: {}", (rona::TranslateEventTypeToStr(e.type)));
  });
  


  auto window_config = rona::WindowConfig();
  window_config.title = "window";
  window_config.width = 800;
  window_config.height = 600;

  auto context_config = rona::ContextConfig();
  context_config.profile = rona::ContextProfile::Core;
  context_config.version_major = 3;
  context_config.version_minor = 3;

  try {
    auto engine = rona::CreateEngine(window_config, context_config);
    
    // rona::ShaderProgram shader("../res/shaders/trig/vs.glsl", "../res/shaders/trig/fs.glsl");
    rona::ShaderProgram shader;
    shader.LoadFromDir("res/shaders/trig");
 
    throw rona::Exception("Violating contracts: Heap-use-after-free.");
    engine.Run();



  } catch (const std::exception& e) {
    rona::Logger::Critical("Exception caught: {}.", e.what());
  }

  return 0;
}
