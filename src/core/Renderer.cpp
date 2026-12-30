#include "Renderer.hpp"
#include "resource/BasicResource.hpp"
#include "resource/ResourceManager.hpp"

#include "graphics/Model.hpp"
#include "graphics/ShaderProgram.hpp"

#include "math/math/matrix_transform.hpp"
#include "math/value_ptr.hpp"
#include "camera/CameraOrbital.hpp"

namespace rona {

auto Renderer::Create() -> Renderer {
  return Renderer();
}

Renderer::~Renderer() {
}
Renderer::Renderer() {
}

auto Renderer::Init() -> void {
  auto* shader = GetResourceManager().Get(BasicResource::Instance().shaders.uv_checkerboard);

  _uniform_buffer.Gen();
  _uniform_buffer.Bind(GL_UNIFORM_BUFFER);
  _uniform_buffer.BufferData(GL_UNIFORM_BUFFER, sizeof(float) * 16 * 2, NULL, GL_STATIC_DRAW);
  shader->UniformBlockBinding("Matrices", 0);
  _uniform_buffer.BindBufferBase(GL_UNIFORM_BUFFER, 0);

  glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

auto Renderer::Begin(CameraOrbital* camera, std::vector<LightPoint>* lights, const RenderConfig& render_config) -> void {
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

  Logger::Debug("Building render build.");
  if (_model_startIndex != _render_models.size()) {
    _currentBuild->models = std::span<const RenderModelData>(_render_models.begin() + _model_startIndex, _render_models.end());
  }
}
auto Renderer::Process() -> void {
  End();

  auto& resources = GetResourceManager();
  const auto* shader = resources.Get(BasicResource::Instance().shaders.uv_checkerboard);

  for (auto& build : _builds) {
    auto camera = build.camera;

    _uniform_buffer.Bind(GL_UNIFORM_BUFFER);
    _uniform_buffer.BufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(float) * 16, math::get_ptr(camera->GetFrustum().GetProjection()));
    _uniform_buffer.BufferSubData(GL_UNIFORM_BUFFER, sizeof(float) * 16, sizeof(float) * 16, math::get_ptr(camera->GetViewMatrix()));
    glBindBuffer(GL_UNIFORM_BUFFER, 0);

    shader->Use();

    /*
    shader->SetVec3("u_viewPos", camera->GetViewPosition());
    shader->SetVec3("u_material.diffuse", math::vector3(0.5, 0, 0));
    shader->SetVec3("u_material.specular", math::vector3(1, 0, 0));
    shader->SetVec3("u_light.diffuse", math::vector3(0.5));
    shader->SetVec3("u_light.specular", math::vector3(1));
    */

    for (auto& model_data : build.models) {
      const auto* model = resources.Get(model_data.handle);

      math::matrix4 transform(1);
      transform = math::translate(transform, math::vector3(0, 0, -5.0f));

      shader->SetMat4("transform", transform);

      for (const auto& mesh : model->meshes) {
        glBindVertexArray(mesh.vao);
        if (mesh.has_faces) {
          glDrawElements(GL_TRIANGLES, mesh.num_indices, GL_UNSIGNED_INT, 0);
        } else {
          glDrawArrays(GL_TRIANGLES, 0, mesh.num_vertices);
        }
      }
    }
  }

  _builds.clear();
  _render_models.clear();
}

auto Renderer::RenderModel(const ResourceHandle<Model>& model, const math::matrix4& transform) -> void {
  if (!IsOnBegin())
    return;
  _render_models.emplace_back(RenderModelData{transform, model});
}

auto Renderer::IsOnBegin() const noexcept -> bool { return _isOnBegin; }

auto CreateRenderer() -> Renderer { return Renderer::Create(); }

} // namespace rona
