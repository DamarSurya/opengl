#pragma once
#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include "types/Types.hpp"

#include "time/Time.hpp"

#include "logger/Logger.hpp"

#include "WindowConfig.hpp"

#include "core/Window.hpp"
#include "core/Renderer.hpp"

#include "scene/SceneInterface.hpp"

#include "event/EventInterface.hpp"
#include "event/Event.hpp"
#include "event/EventDispatcher.hpp"

#include "graphics/gl/GLBuffer.hpp"
#include "graphics/gl/GLProgram.hpp"
#include "graphics/gl/GLShader.hpp"
#include "graphics/gl/GLVertexArray.hpp"

#include "graphics/ShaderProgram.hpp"
#include "graphics/Model.hpp"

#include "resource/ResourceManager.hpp"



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
  auto SetScene(SceneInterface* scene) -> void;
  auto SetFPSLimit(int fps_limit) -> void;
  auto SetExitKey(int key) -> void;
  auto Kill() -> void;

  auto GetWindow() const noexcept -> const Window*;

  Engine(const Engine&) = delete;
  auto operator=(const Engine&) = delete;
  Engine(Engine&& rhs);
  auto operator=(Engine&& rhs) -> Engine&;

private:
  Renderer renderer;
  std::unique_ptr<Impl> _impl{nullptr};
  SceneInterface* _current_scene{nullptr};
  int _exit_key{GLFW_KEY_ESCAPE};
  int _fps_limit{1};
  double _target_frame_time{0.0};
  bool _killed{false};

  Engine() = default;
  Engine(const WindowConfig& window_config);
};
[[nodiscard]]
auto CreateEngine(const WindowConfig& window_config) -> Engine;
} // namespace rona
