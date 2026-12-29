#pragma once
#include "../matrix4x4.hpp"
#include "../vector3.hpp"

namespace math {
auto scale(const matrix4& mat, const vector3& vec) noexcept -> matrix4;
auto translate(const matrix4& mat, const vector3& vec) noexcept -> matrix4;
auto rotate(const matrix4& mat, const vector3& axis) noexcept -> matrix4;

auto perspectiveRH_NO(float fov, float aspect, float near, float far) noexcept -> matrix4;
auto lookAtRH(const vector3& eye, const vector3& center, const vector3& up) noexcept -> matrix4;

} // namespace math
#include "matrix_transform.inl"
