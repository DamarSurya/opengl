#include <iostream>

#include "Engine.hpp"
#include "event/EventDispatcher.hpp"

#include "camera/CameraOrbital.hpp"
#include "glad/glad.h"

#include "graphics/Model.hpp"

#include "math/math.hpp"
#include "math/math/matrix_transform.hpp"

#include "resource/Loader_Model.hpp"
#include "resource/Loader_ShaderProgram.hpp"
#include "resource/ResourceManager.hpp"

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

  rona::CameraOrbital camera;
  math::matrix4 project, view;

  rona::Model model;

  rona::ResourceHandle<rona::Model> handle;

  World() = default;
  auto InitScene() -> void override {
    
    auto& resourceManager = rona::GetResourceManager();
    resourceManager.RegisterResource<rona::Model>(std::make_unique<rona::Loader_Model>());
    resourceManager.RegisterResource<rona::ShaderProgram>(std::make_unique<rona::Loader_ShaderProgram>());


    shaderHandle = resourceManager.Load<rona::ShaderProgram>(rona::LoadingInfo_ShaderProgram("./res/shaders/uv_checker", rona::ShaderType::VSFS));
    handle = resourceManager.Load<rona::Model>(rona::LoadingInfo_Model( "./res/models/cube/cube.obj", aiProcess_Triangulate | aiProcess_JoinIdenticalVertices));


    uniformBuffer.Gen();
    uniformBuffer.Bind(GL_UNIFORM_BUFFER);
    uniformBuffer.BufferData(GL_UNIFORM_BUFFER, sizeof(float) * 16 * 2, NULL, GL_STATIC_DRAW);

    auto shader = resourceManager.Get(shaderHandle);
    shader->UniformBlockBinding("Matrices", 0);
    uniformBuffer.BindBufferBase(GL_UNIFORM_BUFFER, 0);


    camera.radius = 10;
    camera.target = math::vector3(0, 0, -5.0f);
    camera.up = math::vector3(0, 1, 0);

    project = math::perspectiveRH_NO(math::radians(60.0f), (float)WINDOW_WIDTH / 600.0f, 0.1f, 500.0f);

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
    view = camera.GetViewMatrix();

    uniformBuffer.Bind(GL_UNIFORM_BUFFER);
    uniformBuffer.BufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(float) * 16, &project[0][0]);
    uniformBuffer.BufferSubData(GL_UNIFORM_BUFFER, sizeof(float) * 16, sizeof(float) * 16, &view[0][0]);

    glBindBuffer(GL_UNIFORM_BUFFER, 0);
  }
  auto Render() noexcept -> void override {

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0, 0, 0, 1);

    math::matrix4 transform(1);
    // transform = math::scale(transform, math::vector3(2));
    transform = math::rotate(transform, rona::GetTime() * math::radians(90.0f), math::vector3(1, 0, 0));
    transform = math::translate(transform, math::vector3(0, 0, -5));

    auto& man = rona::ResourceManager::Instance();
    auto shader = man.Get(shaderHandle);
    shader->Use();
    shader->SetMat4("transform", transform);

    auto mdl = man.Get(handle);
    if (mdl == nullptr) return;
    for (auto& mesh : mdl->meshes) {
      glBindVertexArray(mesh.vao);
      if (mesh.has_faces) {
        glDrawElements(GL_TRIANGLES, mesh.num_indices, GL_UNSIGNED_INT, 0);
      } else {
        glDrawArrays(GL_TRIANGLES, 0, mesh.num_vertices);
      }
    }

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
