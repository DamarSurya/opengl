#include "BasicResource.hpp"
#include "graphics/Model.hpp"
#include "graphics/ShaderProgram.hpp"

#include "ResourceManager.hpp"
#include "Loader_Model.hpp"
#include "Loader_ShaderProgram.hpp"

#include "logger/Logger.hpp"


namespace rona {

auto BasicResource::Instance() -> BasicResource& {
  static auto obj = BasicResource();
  return obj;
}

BasicResource::~BasicResource() {
  Destroy();
}
auto BasicResource::Destroy() -> void {
  
}
BasicResource::BasicResource() {
  static std::string uv_checkerboard_shader_path = "res/shaders/uv_checkerboard";
  static std::string material_shader_path = "res/shaders/material";

  static std::string cube_model_path = "res/models/cube/cube.obj";
  Logger::Debug("BasicResource: Initialiazing...");
  auto& resourceManager = GetResourceManager();

  shaders.uv_checkerboard = resourceManager.Load<ShaderProgram>(LoadingInfo_ShaderProgram(uv_checkerboard_shader_path, ShaderType::VSFS));
  shaders.material = resourceManager.Load<ShaderProgram>(LoadingInfo_ShaderProgram(material_shader_path, ShaderType::VSFS));

  models.cube = resourceManager.Load<Model>(LoadingInfo_Model(cube_model_path, aiProcess_Triangulate | aiProcess_JoinIdenticalVertices));
  
  Logger::Debug("BasicResource: Initialiazing complete.");
}

} // namespace rona
