#pragma once
#include <vector>
#include <span>

#include "glad/glad.h"
#include "types/Types.hpp"

#include "camera/CameraInterface.hpp"
#include "graphics/gl/GLBuffer.hpp"
#include "graphics/LightPoint.hpp"

#include "resource/ResourceHandle.hpp"

namespace rona {
class ShaderProgram;
class Model;
class MaterialBase;
class Material;
class MaterialColor;

class RenderConfig;
class RenderModelData;
class RenderBuild;
class Renderer;

class CameraOrbital;

auto CreateRenderer() -> Renderer;

}
namespace rona {

class RenderConfig {
public:
  ui32 polygon_mode{GL_FILL};
};

class RenderModelData {
public:
  math::matrix4 transform;
  ResourceHandle<Model> handle;
  MaterialBase* material{nullptr};
  bool isMaterialColor{false};

  RenderModelData(const math::matrix4& p_transform, const ResourceHandle<Model>& p_handle, MaterialBase* p_material, bool p_isMaterialColor) : 
    transform(p_transform), handle(p_handle), material(p_material), isMaterialColor(p_isMaterialColor) {}
};
class RenderBuild {
public:
  RenderConfig render_config;
  CameraInterface* camera{nullptr};
  std::vector<LightPoint>* lights{nullptr};
  std::span<const RenderModelData> models;

};

class Renderer {
private:
  friend class Engine;

public:

  static auto Create() -> Renderer;
  ~Renderer();

  auto Init() -> void;
  
  auto Begin(CameraInterface* camera, std::vector<LightPoint>* lights, const RenderConfig& render_config = RenderConfig()) -> void;
  auto End() -> void;
  auto BuildCurrent() -> void;
  auto Process() -> void;
  auto IsOnBegin() const noexcept -> bool;

  auto RenderModel(const ResourceHandle<Model>& model, const math::matrix4& transform, Material* material) -> void;
  auto RenderModelMaterialColor(const ResourceHandle<Model>& model, const math::matrix4& transform, MaterialColor* material) -> void;

  Renderer(const Renderer& ) = delete;
  auto operator=(const Renderer& ) -> Renderer& = delete;
  Renderer(Renderer&& ) = default;
  auto operator=(Renderer&& ) -> Renderer& = default;

private:
  std::vector<RenderBuild> _builds;
  std::vector<RenderModelData> _render_models;
  GLBuffer _uniform_buffer;
  ResourceHandle<Model> _defaultModel;
  ResourceHandle<ShaderProgram> _defaultShader, _materialShader, _materialColorShader;

  // state
  RenderBuild* _currentBuild{nullptr};
  std::size_t _model_startIndex{0};
  bool _isOnBegin{false};
    

  Renderer();
  auto RenderOnFail(const Model* model, const ShaderProgram* shader, const math::matrix4& transform) -> void;
};

} // namespace rona
