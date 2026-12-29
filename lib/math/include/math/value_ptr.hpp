#pragma once
#include "types/matrix_template.hpp"
#include "types/vector_template.hpp"
#include "types/quaternion_template.hpp"

namespace math {
template <typename T, std::size_t Tsize>
auto get_ptr(const vector_t<T, Tsize>& vec) noexcept -> const T*;
template <typename T, std::size_t Trows, std::size_t Tcols>
auto get_ptr(const matrix_t<T, Trows, Tcols>& mat) noexcept -> const T*;
template <typename T>
auto get_ptr(const quaternion_t<T>& quat) noexcept -> const T*;
} // namespace math
#include "value_ptr.inl"
