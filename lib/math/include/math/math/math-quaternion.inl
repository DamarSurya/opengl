#include "common.hpp"
#include "math-quaternion.hpp"

namespace math {
inline auto magnitude(const quaternion& quat) noexcept -> float {
  float sum{};
  for (std::size_t i{}; i < quat.size; ++i) {
    sum += quat[i] * quat[i];
  }
  return std::sqrt(sum);
}
inline auto length(const quaternion& quat) noexcept -> float {
  float sum{};
  for (std::size_t i{}; i < quat.size; ++i) {
    sum += quat[i] * quat[i];
  }
  return std::sqrt(sum);
}
inline auto normalize(const quaternion& quat) noexcept -> quaternion {
  float mag = magnitude(quat);
  if (mag == 0.0f)
    return quaternion();
  return quat / mag;
}
inline auto conjugate(const quaternion& quat) noexcept -> quaternion {
  return quaternion{quat.a, -quat.i, -quat.j, -quat.k};
}

} // namespace math
