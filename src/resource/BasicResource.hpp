#pragma once
#include "ResourceHandle.hpp"

namespace rona {
class ShaderProgram;
class Model;

class BasicShaderProgram {
public:
  ResourceHandle<ShaderProgram> uv_checkerboard;
  ResourceHandle<ShaderProgram> material;
};
class BasicModel {
public:
  ResourceHandle<Model> cube;   
};

class BasicResource {
public:
  BasicShaderProgram shaders;
  BasicModel models;
  
  static auto Instance() -> BasicResource&;

  ~BasicResource();
  auto Destroy() -> void;

  BasicResource(BasicResource&& ) = delete;
  BasicResource(const BasicResource& ) = delete;
  auto operator=(BasicResource&& ) -> BasicResource& = delete;
  auto operator=(const BasicResource& ) -> BasicResource& = delete;
private:

  BasicResource();
};
} // namespace rona
