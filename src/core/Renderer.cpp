#include "Renderer.hpp"
#include "resource/BasicResource.hpp"
#include "resource/ResourceManager.hpp"

#include "graphics/Model.hpp"
#include "graphics/ShaderProgram.hpp"

#include "camera/CameraOrbital.hpp"
#include "math/math/matrix_transform.hpp"
#include "math/value_ptr.hpp"

#include "graphics/Material.hpp"
#include "graphics/Texture.hpp"
#include "resource/Loader_Model.hpp"
#include "resource/Loader_ShaderProgram.hpp"

namespace rona {

auto CreateRenderer() -> Renderer { return Renderer::Create(); }

auto Renderer::Create() -> Renderer {
  return Renderer();
}

Renderer::~Renderer() {
}
Renderer::Renderer() {
}

auto Renderer::Init() -> void {
  auto& resources = GetResourceManager();
  _defaultShader = resources.Load<ShaderProgram>(LoadingInfo_ShaderProgram("res/shaders/uv_checkerboard", ShaderType::VSFS));
  _materialColorShader = resources.Load<ShaderProgram>(LoadingInfo_ShaderProgram("res/shaders/material_color", ShaderType::VSFS));
  _materialShader = resources.Load<ShaderProgram>(LoadingInfo_ShaderProgram("res/shaders/material", ShaderType::VSFS));
  _defaultModel = resources.Load<Model>(LoadingInfo_Model("res/models/cube/cube.obj", aiProcess_Triangulate | aiProcess_JoinIdenticalVertices));


  auto* shader = GetResourceManager().Get(_defaultShader);
  _uniform_buffer.Gen();
  _uniform_buffer.Bind(GL_UNIFORM_BUFFER);
  _uniform_buffer.BufferData(GL_UNIFORM_BUFFER, sizeof(float) * 16 * 2, NULL, GL_STATIC_DRAW);
  shader->UniformBlockBinding("Matrices", 0);
  _uniform_buffer.BindBufferBase(GL_UNIFORM_BUFFER, 0);
  resources.Get(_materialShader)->UniformBlockBinding("Matrices", 0);
  resources.Get(_materialColorShader)->UniformBlockBinding("Matrices", 0);

  glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

auto Renderer::Begin(CameraInterface* camera, std::vector<LightPoint>* lights, const RenderConfig& render_config) -> void {
  if (IsOnBegin())
    return;
  _isOnBegin = true;

  _currentBuild = &_builds.emplace_back(RenderBuild());
  _currentBuild->render_config = render_config;
  _currentBuild->camera = camera;
  _currentBuild->lights = lights;

  _model_startIndex = _render_models.size();
}
auto Renderer::End() -> void {
  if (!IsOnBegin())
    return;

  BuildCurrent();

  _isOnBegin = false;
  _model_startIndex = 0;
  _currentBuild = nullptr;
}
auto Renderer::BuildCurrent() -> void {

  if (_model_startIndex != _render_models.size()) {
    _currentBuild->models = std::span<const RenderModelData>(_render_models.begin() + _model_startIndex, _render_models.end());
  }
}
auto Renderer::Process() -> void {
  End();

  auto& resources = GetResourceManager();
  const auto* defaultShader = resources.Get(_defaultShader);
  const auto* defaultModel = resources.Get(_defaultModel);
  const auto* materialShader = resources.Get(_materialShader);
  const auto* materialColorShader = resources.Get(_materialColorShader);

  const auto* shader = resources.Get(_materialShader);

  for (auto& build : _builds) {
    auto camera = build.camera;
    auto& light = build.lights->front();

    _uniform_buffer.Bind(GL_UNIFORM_BUFFER);
    _uniform_buffer.BufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(float) * 16, math::get_ptr(camera->GetFrustum().GetProjection()));
    _uniform_buffer.BufferSubData(GL_UNIFORM_BUFFER, sizeof(float) * 16, sizeof(float) * 16, math::get_ptr(camera->GetViewMatrix()));
    glBindBuffer(GL_UNIFORM_BUFFER, 0);

    {
      shader = materialShader;
      shader->Use();
      shader->SetVec3("u_viewPos", camera->GetViewPosition());
      shader->SetVec3("u_lightPoint.position", light.position);
      shader->SetVec3("u_lightPoint.ambient", light.ambient);
      shader->SetVec3("u_lightPoint.diffuse", light.diffuse);
      shader->SetVec3("u_lightPoint.specular", light.specular);
      shader->Set1f("u_lightPoint.constant", light.constant);
      shader->Set1f("u_lightPoint.linear", light.linear);
      shader->Set1f("u_lightPoint.quadratic", light.quadratic);
    }
    {
      shader = materialColorShader;
      shader->Use();
      shader->SetVec3("u_viewPos", camera->GetViewPosition());
      shader->SetVec3("u_lightPoint.position", light.position);
      shader->SetVec3("u_lightPoint.ambient", light.ambient);
      shader->SetVec3("u_lightPoint.diffuse", light.diffuse);
      shader->SetVec3("u_lightPoint.specular", light.specular);
      shader->Set1f("u_lightPoint.constant", light.constant);
      shader->Set1f("u_lightPoint.linear", light.linear);
      shader->Set1f("u_lightPoint.quadratic", light.quadratic);
    }

    for (auto& model_data : build.models) {
      const auto* model = resources.Get(model_data.handle);

      if (model == nullptr) {
        Logger::Debug("Renderer::Process(): Failed to render model. Model with id {} does not exist.", model_data.handle.id());
        RenderOnFail(defaultModel, defaultShader, model_data.transform);
        continue;
      } else if (model_data.material == nullptr) {
        Logger::Debug("Renderer::Process(): Failed to render model. Material pointer is null.");
        RenderOnFail(defaultModel, defaultShader, model_data.transform);
        continue;
      }

      if (!model_data.isMaterialColor) {
        shader = materialShader;
        auto* material = static_cast<Material*>(model_data.material);
        auto* diffuse = resources.Get(material->diffuse);
        auto* specular = resources.Get(material->specular);
        shader->Use();
        shader->Set1i("u_material.diffuse", 0);
        shader->Set1i("u_material.specular", 1);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuse->id);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, specular->id);
        shader->Set1f("u_material.shine", material->shine);
      } else {
        shader = materialColorShader;
        auto* material = static_cast<MaterialColor*>(model_data.material);
        shader->Use();
        shader->SetMat4("u_transform", model_data.transform);
        shader->SetVec3("u_material.ambient", material->ambient);
        shader->SetVec3("u_material.diffuse", material->diffuse);
        shader->SetVec3("u_material.specular", material->specular);
        shader->Set1f("u_material.shine", material->shine);
      }

      shader->SetMat4("u_transform", model_data.transform);
      model->Render();
    }
  }

  _builds.clear();
  _render_models.clear();
}

auto Renderer::RenderModel(const ResourceHandle<Model>& model, const math::matrix4& transform, Material* material) -> void {
  if (!IsOnBegin()) {
    return;
  }
  _render_models.emplace_back(transform, model, material, false);
}
auto Renderer::RenderModelMaterialColor(const ResourceHandle<Model>& model, const math::matrix4& transform, MaterialColor* material) -> void {
  if (!IsOnBegin()) {
    return;
  }
  _render_models.emplace_back(transform, model, material, true);
}

auto Renderer::IsOnBegin() const noexcept -> bool { return _isOnBegin; }

auto Renderer::RenderOnFail(const Model* model, const ShaderProgram* shader, const math::matrix4& transform) -> void {
  shader->Use();
  shader->SetMat4("u_transform", transform);
  model->Render();
}

} // namespace rona
