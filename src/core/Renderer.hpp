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
class Model;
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
  
};
class RenderBuild {
public:
  RenderConfig render_config;
  CameraOrbital* camera{nullptr};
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
  
  auto Begin(CameraOrbital* camera, std::vector<LightPoint>* lights, const RenderConfig& render_config = RenderConfig()) -> void;
  auto End() -> void;
  auto BuildCurrent() -> void;
  auto Process() -> void;
  auto IsOnBegin() const noexcept -> bool;

  auto RenderModel(const ResourceHandle<Model>& model, const math::matrix4& transform) -> void;

  Renderer(const Renderer& ) = delete;
  auto operator=(const Renderer& ) -> Renderer& = delete;
  Renderer(Renderer&& ) = default;
  auto operator=(Renderer&& ) -> Renderer& = default;

private:
  std::vector<RenderBuild> _builds;
  std::vector<RenderModelData> _render_models;
  GLBuffer _uniform_buffer;

  // state
  RenderBuild* _currentBuild{nullptr};
  std::size_t _model_startIndex{0};
  bool _isOnBegin{false};
    

  Renderer();

  

};

} // namespace rona
