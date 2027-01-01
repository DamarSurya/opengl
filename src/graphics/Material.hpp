#pragma once
#include "math/vector3.hpp"

namespace rona {
class Texture;

class MaterialBase {
public:
  virtual ~MaterialBase() {}
};

class Material : public MaterialBase {
public:
  Texture* diffuse{nullptr};
  Texture* specular{nullptr};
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
