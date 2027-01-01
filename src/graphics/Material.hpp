#pragma once
#include "math/vector3.hpp"
#include "resource/ResourceHandle.hpp"

namespace rona {
class Texture;

class MaterialBase {
public:
  virtual ~MaterialBase() {}
};

class Material : public MaterialBase {
public:
  ResourceHandle<Texture> diffuse;
  ResourceHandle<Texture> specular;
  float shine{};
};

class MaterialColor : public MaterialBase {
public:
  math::vector3 ambient;
  math::vector3 diffuse;
  math::vector3 specular;
  float shine{};

  MaterialColor() = default;

};
} // namespace rona
