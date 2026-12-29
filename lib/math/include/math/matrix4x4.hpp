#pragma once
#include "matrix_template.hpp"

namespace math {
using matrix4 = matrix_t<float, 4, 4>;
using dmatrix4 = matrix_t<double, 4, 4>;
using imatrix4 = matrix_t<int, 4, 4>;
using uimatrix4 = matrix_t<unsigned int, 4, 4>;

template <typename T>
class matrix_t<T, 4, 4> {
public:
  static_assert(std::is_arithmetic_v<T>);
  using type = T;
  static constexpr std::size_t rows = 4;
  static constexpr std::size_t columns = 4;
  static constexpr std::size_t size = rows * columns;

  constexpr matrix_t() noexcept = default;
  template <typename U>
  explicit constexpr matrix_t(U v) noexcept;
  template <typename X0, typename Y0, typename Z0, typename W0,
            typename X1, typename Y1, typename Z1, typename W1,
            typename X2, typename Y2, typename Z2, typename W2,
            typename X3, typename Y3, typename Z3, typename W3>
  explicit constexpr matrix_t(X0 x0, Y0 y0, Z0 z0, W0 w0,
                              X1 x1, Y1 y1, Z1 z1, W1 w1,
                              X2 x2, Y2 y2, Z2 z2, W2 w2,
                              X3 x3, Y3 y3, Z3 z3, W3 w3) noexcept;

  constexpr matrix_t(matrix_t<T, 4, 4>&& rhs) noexcept = default;
  constexpr matrix_t(const matrix_t<T, 4, 4>& rhs) noexcept = default;

  constexpr auto swap(matrix_t<T, 4, 4>& rhs) noexcept -> void;

  template <typename U>
  constexpr auto operator*(const U scalar) const noexcept -> matrix_t<T, 4, 4>;
  template <typename U>
  constexpr auto operator/(const U scalar) const noexcept -> matrix_t<T, 4, 4>;
  template <typename U>
  constexpr auto operator*=(const U scalar) noexcept -> matrix_t<T, 4, 4>&;
  template <typename U>
  constexpr auto operator/=(const U scalar) noexcept -> matrix_t<T, 4, 4>&;

  constexpr auto operator*(const matrix_t<T, 4, 4>& rhs) const noexcept -> matrix_t<T, 4, 4>;
  constexpr auto operator+(const matrix_t<T, 4, 4>& rhs) const noexcept -> matrix_t<T, 4, 4>;
  constexpr auto operator-(const matrix_t<T, 4, 4>& rhs) const noexcept -> matrix_t<T, 4, 4>;
  constexpr auto operator*=(const matrix_t<T, 4, 4>& rhs) noexcept -> matrix_t<T, 4, 4>&;
  constexpr auto operator+=(const matrix_t<T, 4, 4>& rhs) noexcept -> matrix_t<T, 4, 4>&;
  constexpr auto operator-=(const matrix_t<T, 4, 4>& rhs) noexcept -> matrix_t<T, 4, 4>&;

  constexpr auto operator[](std::size_t i) noexcept -> T*;
  constexpr auto operator[](std::size_t i) const noexcept -> const T*;

  constexpr auto operator=(matrix_t<T, 4, 4>&& rhs) noexcept -> matrix_t<T, 4, 4>& = default;
  constexpr auto operator=(const matrix_t<T, 4, 4>& rhs) noexcept -> matrix_t<T, 4, 4>& = default;

private:
  std::array<std::array<T, 4>, 4> _value{};
};

} // namespace math
#include "matrix4x4.inl"
