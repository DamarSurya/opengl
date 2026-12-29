#pragma once
#include "../vector3.hpp"
#include "../vector_template.hpp"
#include "../quaternion_template.hpp"

#include "../concepts.hpp"

#include <type_traits>

namespace math {

template <typename T>
  requires IsFloatingPoint<T>
constexpr auto radians(T degree_unit) noexcept -> T;
template <typename T>
  requires IsFloatingPoint<T>
constexpr auto degrees(T radian_unit) noexcept -> T;

template <typename T>
  requires IsFloatingPoint<T>
auto sin(T angle) noexcept -> T;
template <typename T>
  requires IsFloatingPoint<T>
auto cos(T angle) noexcept -> T;
template <typename T>
  requires IsFloatingPoint<T>
auto tan(T angle) noexcept -> T;

template <typename T>
  requires IsFloatingPoint<T>
auto arcsin(T angle) noexcept -> T;
template <typename T>
  requires IsFloatingPoint<T>
auto arccos(T angle) noexcept -> T;
template <typename T>
  requires IsFloatingPoint<T>
auto arctan(T angle) noexcept -> T;

template <typename T>
  requires ValidNumeric<T>
auto clamp(const T& val, const T& min_val, const T& max_val) noexcept -> T;

template <typename T, std::size_t Tsize, typename ResultT = std::conditional_t<std::is_integral_v<T>, double, T>>
auto length(const vector_t<T, Tsize>& vec) noexcept -> ResultT;
template <typename T, std::size_t Tsize, typename ResultT = std::conditional_t<std::is_integral_v<T>, double, T>>
auto magnitude(const vector_t<T, Tsize>& vec) noexcept -> ResultT;
template <typename T, std::size_t Tsize, typename ResultT = std::conditional_t<std::is_integral_v<T>, double, T>>
auto normalize(const vector_t<T, Tsize>& vec) noexcept -> vector_t<ResultT, Tsize>;

template <typename T, std::size_t Tsize>
auto distance(const vector_t<T, Tsize>& lhs, const vector_t<T, Tsize>& rhs) noexcept -> vector_t<T, Tsize>;
template <typename T, std::size_t Tsize>
auto dot(const vector_t<T, Tsize>& lhs, const vector_t<T, Tsize>& rhs) noexcept -> T;
auto cross(const vector3& lhs, const vector3& rhs) noexcept -> vector3;
template <typename T, std::size_t Tsize, typename ResultT = std::conditional_t<std::is_integral_v<T>, double, T>>
auto angle(const vector_t<T, Tsize>& lhs, const vector_t<T, Tsize>& rhs) noexcept -> ResultT;



} // namespace math
#include "common.inl"
