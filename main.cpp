#include <iostream>

#include "Engine.hpp"
#include "event/EventDispatcher.hpp"

#include "glad/glad.h"
#include <glm/gtc/matrix_transform.hpp>
#include "camera/CameraOrbital.hpp"

#include "graphics/Model.hpp"

const float cubeVertices[] = {
    // Positions          // Normals           // UVs       // Colors (RGB)
    // Front face (+Z) - Red
    -0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,  0.0f, 0.0f,  1.0f, 0.2f, 0.2f,
     0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,  1.0f, 0.0f,  1.0f, 0.2f, 0.2f,
     0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,  1.0f, 1.0f,  1.0f, 0.2f, 0.2f,
     0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,  1.0f, 1.0f,  1.0f, 0.2f, 0.2f,
    -0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,  0.0f, 1.0f,  1.0f, 0.2f, 0.2f,
    -0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,  0.0f, 0.0f,  1.0f, 0.2f, 0.2f,

    // Back face (-Z) - Cyan
     0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,  0.0f, 0.0f,  0.2f, 0.8f, 0.8f,
    -0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,  1.0f, 0.0f,  0.2f, 0.8f, 0.8f,
    -0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,  1.0f, 1.0f,  0.2f, 0.8f, 0.8f,
    -0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,  1.0f, 1.0f,  0.2f, 0.8f, 0.8f,
     0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,  0.0f, 1.0f,  0.2f, 0.8f, 0.8f,
     0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,  0.0f, 0.0f,  0.2f, 0.8f, 0.8f,

    // Left face (-X) - Green
    -0.5f, -0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,  0.2f, 0.9f, 0.2f,
    -0.5f, -0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,  0.2f, 0.9f, 0.2f,
    -0.5f,  0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,  0.2f, 0.9f, 0.2f,
    -0.5f,  0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,  0.2f, 0.9f, 0.2f,
    -0.5f,  0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,  0.2f, 0.9f, 0.2f,
    -0.5f, -0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,  0.2f, 0.9f, 0.2f,

    // Right face (+X) - Yellow
     0.5f, -0.5f,  0.5f,   1.0f,  0.0f,  0.0f,  0.0f, 0.0f,  0.9f, 0.9f, 0.2f,
     0.5f, -0.5f, -0.5f,   1.0f,  0.0f,  0.0f,  1.0f, 0.0f,  0.9f, 0.9f, 0.2f,
     0.5f,  0.5f, -0.5f,   1.0f,  0.0f,  0.0f,  1.0f, 1.0f,  0.9f, 0.9f, 0.2f,
     0.5f,  0.5f, -0.5f,   1.0f,  0.0f,  0.0f,  1.0f, 1.0f,  0.9f, 0.9f, 0.2f,
     0.5f,  0.5f,  0.5f,   1.0f,  0.0f,  0.0f,  0.0f, 1.0f,  0.9f, 0.9f, 0.2f,
     0.5f, -0.5f,  0.5f,   1.0f,  0.0f,  0.0f,  0.0f, 0.0f,  0.9f, 0.9f, 0.2f,

    // Top face (+Y) - Blue
    -0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,  0.0f, 0.0f,  0.2f, 0.4f, 1.0f,
     0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,  1.0f, 0.0f,  0.2f, 0.4f, 1.0f,
     0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,  1.0f, 1.0f,  0.2f, 0.4f, 1.0f,
     0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,  1.0f, 1.0f,  0.2f, 0.4f, 1.0f,
    -0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,  0.0f, 1.0f,  0.2f, 0.4f, 1.0f,
    -0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,  0.0f, 0.0f,  0.2f, 0.4f, 1.0f,

    // Bottom face (-Y) - Magenta
    -0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,  0.0f, 0.0f,  0.9f, 0.2f, 0.9f,
     0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,  1.0f, 0.0f,  0.9f, 0.2f, 0.9f,
     0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,  1.0f, 1.0f,  0.9f, 0.2f, 0.9f,
     0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,  1.0f, 1.0f,  0.9f, 0.2f, 0.9f,
    -0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,  0.0f, 1.0f,  0.9f, 0.2f, 0.9f,
    -0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,  0.0f, 0.0f,  0.9f, 0.2f, 0.9f
};


class World : public rona::SceneInterface {
public:
  rona::GLVertexArray vao;
  rona::GLBuffer vbo;
  rona::ShaderProgram shader;

  rona::CameraOrbital camera;
  glm::mat4 project, view;

  rona::Model model;

  World() = default;
  auto InitScene() -> void override {
    shader.Load("res/shaders/material/vs.glsl", "res/shaders/material/fs.glsl");

    vao.Gen();
    vbo.Gen();

    vao.Bind();
    vbo.Bind(GL_ARRAY_BUFFER);
    vbo.BufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 11, (void*)0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 11, (void*)(sizeof(float) * 3));
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 11, (void*)(sizeof(float) * 6));
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 11, (void*)(sizeof(float) * 8));

    glBindVertexArray(0);

    model.Load("./res/models/cube/Untitled.gltf", aiProcess_OptimizeMeshes);

    camera.radius = 10;
    camera.target = glm::vec3(0, 0, -5.0f);
    camera.up = glm::vec3(0, 1, 0);

    project = glm::perspectiveRH(glm::radians(60.0f), 400.0f/400.0f, 0.1f, 500.0f);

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
  }
  auto Render() noexcept -> void override {

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0, 0, 0, 1);

    glm::mat4 transform(1);
    transform = glm::translate(transform, glm::vec3(0, 0, -5));
    transform = glm::rotate(transform, glm::radians(90.0f), glm::vec3(1, 0, 0));

    this->shader.Use();
    shader.SetMat4("projection", project);
    shader.SetMat4("view", camera.GetViewMatrix());
    shader.SetMat4("transform", transform);
    shader.SetVec3("u_material.diffuse", glm::vec3(0.5, 0, 0 ));
    shader.SetVec3("u_light.diffuse", glm::vec3(0.5));
    //shader.SetVec3("u_viewPos", camera.pos);
    shader.SetVec3("u_light.pos", glm::vec3(-2, 4, -7));

    this->vao.Bind();
    glDrawArrays(GL_TRIANGLES, 0, 36);



  }

  ~World() {
    Logger::Debug("~World()");
  }
};


auto main(int argc, char** argv) -> int {
  spdlog::set_level(spdlog::level::debug);

  rona::WindowConfig config;
  config.title = "window";
  config.width = 400;
  config.height = 400;
  config.version_major = 3;
  config.version_minor = 3;
  config.SetHint(GLFW_RESIZABLE, GLFW_FALSE);
  config.SetHint(GLFW_VISIBLE, GLFW_TRUE);

  auto& dispatcher = rona::EventDispatcher::Instance();

  auto keyListener = dispatcher.On<rona::KeyEvent>([]() {
    const auto e = rona::GetEventDispatcher().GetCurrentEvent<rona::KeyEvent>();
    Logger::Info("Key event. {}", e->key);
  });
  auto mousePos = dispatcher.On<rona::CursorPosEvent>([]() {
    const auto e = rona::GetEventDispatcher().GetCurrentEvent<rona::CursorPosEvent>();
    Logger::Info("MousePosEvent: {}, {}.", e->x, e->y);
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
