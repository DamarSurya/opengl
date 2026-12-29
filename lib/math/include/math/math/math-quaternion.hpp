#pragma once
#include "../types-decl.hpp"

namespace math {
auto magnitude(const quaternion& quat) noexcept -> float;
auto length(const quaternion& quat) noexcept -> float;
auto normalize(const quaternion& quat) noexcept -> quaternion;
auto conjugate(const quaternion& quat) noexcept -> quaternion;
} // namespace math

#include "math-quaternion.inl"
