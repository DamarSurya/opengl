#include "Engine.hpp"

#include "types/GLTypes.hpp"

auto main(int argc, char** argv) -> int {
  rona::Logger::SetLevel(rona::Logger::debug);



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

  } catch (const std::exception& e) {
    rona::Logger::Critical("Exception caught: {}.", e.what());
  }

  return 0;
}
