#include <iostream>

#include "Engine.hpp"
#include "event/EventDispatcher.hpp"

#include "camera/CameraOrbital.hpp"
#include "glad/glad.h"

#include "graphics/Model.hpp"

#include "math/math.hpp"
#include "math/math/matrix_transform.hpp"
#include "math/value_ptr.hpp"

#include "resource/BasicResource.hpp"

auto Print(const math::matrix4& mat) {
  for (std::size_t i{}; i < 4; ++i) {
    for (std::size_t j{}; j < 4; ++j) {
      std::cout << mat[i][j] << ", ";
    }
    std::cout << "\n";
  }
}

constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;

class World : public rona::SceneInterface {
public:
  rona::GLVertexArray vao;
  rona::GLBuffer vbo;
  rona::GLBuffer uniformBuffer;
  rona::ResourceHandle<rona::ShaderProgram> shaderHandle;

  const float aspectRatio{(float)WINDOW_WIDTH / WINDOW_HEIGHT};
  const float cameraPov{60.0f};
  const float cameraRadius{10.0f};
  const math::vector3 cameraTarget{0, 0, -5.0f};
  const math::vector3 cameraUp{0, 1, 0};

  rona::CameraOrbital camera = rona::CameraOrbital(rona::Frustum(math::radians(cameraPov), aspectRatio, 0.1f, 100.0f), cameraRadius, cameraTarget, cameraUp);
  rona::ResourceHandle<rona::Model> modelHandle;

  World() = default;
  auto InitScene() -> void override {

    auto& resourceManager = rona::GetResourceManager();
    shaderHandle = rona::BasicResource::Instance().shaders.uv_checkerboard;
    modelHandle = rona::BasicResource::Instance().models.cube;

    uniformBuffer.Gen();
    uniformBuffer.Bind(GL_UNIFORM_BUFFER);
    uniformBuffer.BufferData(GL_UNIFORM_BUFFER, sizeof(float) * 16 * 2, NULL, GL_STATIC_DRAW);



    glEnable(GL_DEPTH_TEST);
    glfwSetInputMode((GLFWwindow*)GetEngine()->GetWindow()->GetHandle(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
  }
  auto Update(double dt) noexcept -> void override {
    static auto t = rona::GetTime();

    if (rona::GetTime() - t > 1.0) {
      Logger::Debug("FPS: {}, deltatime: {}.", rona::GetFPS(), rona::GetFrameTime());
      t = rona::GetTime();
    }
    camera.Update();
    camera.Calculate();
  }
  std::vector<rona::LightPoint> lights = {
      rona::LightPoint(math::vector3(-2, 5, -4), math::vector3(0.2f), math::vector3(0.5f), math::vector3(1)),
  };
  auto Render(rona::Renderer* renderer) noexcept -> void override {

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0, 0, 0, 1);

    math::matrix4 transform(1);
    // transform = math::scale(transform, math::vector3(2));
    transform = math::rotate(transform, rona::GetTime() * math::radians(90.0f), math::vector3(1, 0, 0));
    transform = math::translate(transform, math::vector3(0, 0, -5));

    auto& resources = rona::GetResourceManager();
    auto shader = resources.Get(shaderHandle);
    auto model = resources.Get(modelHandle);

    assert(shader != nullptr);
    assert(model != nullptr);


    renderer->Begin(&camera, &lights);

    renderer->RenderModel(modelHandle, transform);

    renderer->End();
  }

  ~World() {
    Logger::Debug("~World()");
  }
};

auto main(int argc, char** argv) -> int {
  spdlog::set_level(spdlog::level::debug);

  rona::WindowConfig config;
  config.title = "window";
  config.width = WINDOW_WIDTH;
  config.height = WINDOW_HEIGHT;
  config.version_major = 3;
  config.version_minor = 3;
  config.SetHint(GLFW_RESIZABLE, GLFW_FALSE);
  config.SetHint(GLFW_VISIBLE, GLFW_TRUE);
  config.SetHint(GLFW_CENTER_CURSOR, GLFW_TRUE);

  auto& dispatcher = rona::EventDispatcher::Instance();
  auto keyListener = dispatcher.On<rona::KeyEvent>([]() {
    const auto e = rona::GetEventDispatcher().GetCurrentEvent<rona::KeyEvent>();
    Logger::Info("Key event. id: {}, name: {}", e->key, glfwGetKeyName(e->key, e->scancode));
  });

  try {
    auto engine = rona::CreateEngine(config);
    engine.GetWindow()->SetSwapInterval(0);
    engine.SetFPSLimit(180);

    auto main_scene = World();

    engine.SetScene(&main_scene);
    engine.Run();

  } catch (const std::exception& e) {
    Logger::Critical(e.what());
  }

  return 0;
}
