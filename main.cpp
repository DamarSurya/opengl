#include <iostream>

#include "Engine.hpp"
#include "event/EventDispatcher.hpp"

#include "camera/CameraOrbital.hpp"
#include "camera/CameraFPS.hpp"
#include "glad/glad.h"

#include "graphics/Model.hpp"
#include "graphics/Material.hpp"

#include "math/math.hpp"
#include "math/math/matrix_transform.hpp"
#include "math/value_ptr.hpp"

#include "resource/BasicResource.hpp"
#include "resource/Loader_Model.hpp"
#include "resource/Loader_ShaderProgram.hpp"

#include "misc/vertices_data.hpp"
#include "graphics/Texture.hpp"

#include "algorithm/procedural_mesh.hpp"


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
  const float cameraRadius{15.0f};
  const math::vector3 cameraTarget{0, 0, -5.0f};
  const math::vector3 cameraUp{0, 1, 0};

  //rona::CameraOrbital camera = rona::CameraOrbital(rona::Frustum(math::radians(cameraPov), aspectRatio, 0.1f, 100.0f), cameraRadius, cameraTarget, cameraUp);
  rona::CameraFPS camera = rona::CameraFPS(rona::Frustum(math::radians(cameraPov), aspectRatio, 0.1f, 1000.0f), math::vector3(0), cameraTarget, cameraUp);
  rona::ModelHandle cubeModel, quad_sphere, planeModel;
  rona::Model grid;

  rona::MaterialColor material;
  rona::TextureHandle diffuse, specular;
  rona::Material mat;

  World() = default;
  auto InitScene() -> void override {

    auto& resources = rona::GetResourceManager();
    cubeModel = resources.Load<rona::Model>(rona::LoadingInfo_Model("res/models/cube/cube.obj", aiProcess_Triangulate | aiProcess_JoinIdenticalVertices));
    quad_sphere = resources.Load<rona::Model>(rona::LoadingInfo_Model("res/models/quad_sphere.obj", aiProcess_Triangulate | aiProcess_JoinIdenticalVertices));
    planeModel = resources.Load<rona::Model>(rona::LoadingInfo_Model("res/models/plane.obj", aiProcess_Triangulate | aiProcess_JoinIdenticalVertices));
    grid = rona::GenerateGrid(100);
    resources.Create(grid);

    shaderHandle = resources.Load<rona::ShaderProgram>(rona::LoadingInfo_ShaderProgram("res/shaders/material", rona::ShaderType::VSFS));

    uniformBuffer.Gen();
    uniformBuffer.Bind(GL_UNIFORM_BUFFER);
    uniformBuffer.BufferData(GL_UNIFORM_BUFFER, sizeof(float) * 16 * 2, NULL, GL_STATIC_DRAW);

    material.ambient = math::vector3(1, 0, 0);
    material.diffuse = math::vector3(1, 0, 0);
    material.specular = math::vector3(0.5, 0, 0);
    material.shine = 32;

    diffuse = resources.Create(rona::LoadTexture("./res/textures/wooden_floor_diff.jpg", false));
    specular = resources.Create(rona::LoadTexture("./res/textures/wooden_floor_specular.jpg", false));
    
    mat.diffuse = diffuse;
    mat.specular = specular;
    mat.shine = 128;
  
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

    auto& resources = rona::GetResourceManager();
    auto shader = resources.Get(shaderHandle);
    auto plane = &grid;
    auto diff = resources.Get(diffuse);
    auto spec = resources.Get(specular);
  
    transform = math::matrix4(1);
    transform = math::scale(transform, math::vector3(10));
    transform = math::translate(transform, math::vector3(0, -3, -5));
    auto& light = lights.front();

    shader->Use();
    shader->Set1i("u_material.diffuse", 0);
    shader->Set1i("u_material.specular", 1);
    shader->SetMat4("u_transform", transform);
    shader->SetVec3("u_viewPos", camera.GetViewPosition());
    shader->SetVec3("u_lightPoint.position", light.position);
    shader->SetVec3("u_lightPoint.ambient", light.ambient);
    shader->SetVec3("u_lightPoint.diffuse", light.diffuse);
    shader->SetVec3("u_lightPoint.specular", light.specular);
    shader->Set1f("u_lightPoint.constant", light.constant);
    shader->Set1f("u_lightPoint.linear", light.linear);
    shader->Set1f("u_lightPoint.quadratic", light.quadratic);
    shader->Set1f("u_material.shine", material.shine);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, diff->id);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, spec->id);
    plane->Render();



    renderer->Begin(&camera, &lights);

    transform = math::matrix4(1);
    transform = math::translate(transform, math::vector3(0, 0, -5));
    renderer->RenderModelMaterialColor(cubeModel, transform, &material);

    transform = math::matrix4(1);
    transform = math::translate(transform, math::vector3(0, 0, 0.0));
    renderer->RenderModelMaterialColor(rona::ModelHandle(), transform, &material);   

  
    transform = math::matrix4(1);
    transform = math::translate(transform, math::vector3(3, 0, 0));
    renderer->RenderModel(quad_sphere, transform, &mat);
  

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
