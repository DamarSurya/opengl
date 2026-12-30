#include "Frustum.hpp"
#include "math/math/matrix_transform.hpp"

namespace rona {

auto Frustum::Calculate() noexcept -> void {
  projection = math::perspectiveRH_NO(fov, aspect, near, far);
}
auto Frustum::GetProjection() const noexcept -> math::matrix4 {
  return projection;
}
} // namespace rona
