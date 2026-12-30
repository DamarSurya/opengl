#pragma once
#include "math/vector3.hpp"

namespace rona {
class LightPoint {
public:
  math::vector3 position;
  math::vector3 ambient;
  math::vector3 diffuse;
  math::vector3 specular;
  LightPoint() = default;
  LightPoint(const math::vector3& p_pos, const math::vector3& p_ambient, const math::vector3& p_diffuse, const math::vector3& p_specular) : 
    position(p_pos), ambient(p_ambient), diffuse(p_diffuse), specular(p_specular) {}
};
} // namespace rona
