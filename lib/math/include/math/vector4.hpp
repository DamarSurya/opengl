#pragma once
#include "vector_template.hpp"

namespace math {
using vector4 = vector_t<float, 4>;
using dvector4 = vector_t<double, 4>;
using ivector4 = vector_t<int, 4>;
using uivector4 = vector_t<unsigned int, 4>;

template <typename T>
class vector_t<T, 4> {
public:
  using Type = T;
  static constexpr std::size_t size = 4;

  union {
    struct { T x{}, y{}, z{}, w{}; };
  };

  constexpr vector_t() noexcept = default;
  template <typename U>
  constexpr vector_t(U value) noexcept;
  template <typename X, typename Y, typename Z, typename W>
  constexpr vector_t(X p_x, Y p_y, Z p_z, W p_w) noexcept;
  template <typename W>
  constexpr vector_t(const vector_t<T, 3>& vec, W p_w);
  template <typename Z, typename W>
  constexpr vector_t(const vector_t<T, 2>& vec, Z p_z, W p_w);

  constexpr vector_t( vector_t<T, 4>&& rhs) noexcept = default;
  constexpr vector_t(const vector_t<T, 4>& rhs) noexcept = default;


  template <typename U>
  constexpr auto operator*(U scalar) const noexcept -> vector_t<T, 4>;
  template <typename U>
  constexpr auto operator/(U scalar) const noexcept -> vector_t<T, 4>;
  template <typename U>
  constexpr auto operator*=(U scalar) noexcept -> vector_t<T, 4>&;
  template <typename U>
  constexpr auto operator/=(U scalar) noexcept -> vector_t<T, 4>&;

  constexpr auto operator*(const vector_t<T, 4>& rhs) const noexcept -> vector_t<T, 4>;
  constexpr auto operator/(const vector_t<T, 4>& rhs) const noexcept -> vector_t<T, 4>;
  constexpr auto operator+(const vector_t<T, 4>& rhs) const noexcept -> vector_t<T, 4>;
  constexpr auto operator-(const vector_t<T, 4>& rhs) const noexcept -> vector_t<T, 4>;
  constexpr auto operator*=(const vector_t<T, 4>& rhs) noexcept -> vector_t<T, 4>&;
  constexpr auto operator/=(const vector_t<T, 4>& rhs) noexcept -> vector_t<T, 4>&;
  constexpr auto operator+=(const vector_t<T, 4>& rhs) noexcept -> vector_t<T, 4>&;
  constexpr auto operator-=(const vector_t<T, 4>& rhs) noexcept -> vector_t<T, 4>&;

  constexpr auto operator=(vector_t<T, 4>&& rhs) noexcept -> vector_t& = default;
  constexpr auto operator=(const vector_t<T, 4>& rhs) noexcept -> vector_t& = default;

  constexpr auto operator[](std::size_t i) noexcept -> T&;
  constexpr auto operator[](std::size_t i) const noexcept -> const T&;
};
} // namespace math
#include "vector4.hpp"
