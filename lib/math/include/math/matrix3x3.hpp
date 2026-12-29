#pragma once
#include "matrix_template.hpp"

namespace math {
using matrix3 = matrix_t<float, 3, 3>;
using dmatrix3 = matrix_t<double, 3, 3>;
using imatrix3 = matrix_t<int, 3, 3>;
using uimatrix3 = matrix_t<unsigned int, 3, 3>;

template <typename T>
class matrix_t<T, 3, 3> {
public:
  static_assert(std::is_arithmetic_v<T>);
  using type = T;
  static constexpr std::size_t rows = 3;
  static constexpr std::size_t columns = 3;
  static constexpr std::size_t size = rows * columns;

  constexpr matrix_t() noexcept = default;
  template <typename U>
  explicit constexpr matrix_t(U v) noexcept;
  template <typename X0, typename Y0, typename Z0,
            typename X1, typename Y1, typename Z1,
            typename X2, typename Y2, typename Z2>
  explicit constexpr matrix_t(X0 x0, Y0 y0, Z0 z0,
                              X1 x1, Y1 y1, Z1 z1,
                              X2 x2, Y2 y2, Z2 z2) noexcept;

  constexpr matrix_t(matrix_t<T, 3, 3>&& rhs) noexcept = default;
  constexpr matrix_t(const matrix_t<T, 3, 3>& rhs) noexcept = default;

  constexpr auto swap(matrix_t<T, 3, 3>& rhs) noexcept -> void;

  template <typename U>
  constexpr auto operator*(const U scalar) const noexcept -> matrix_t<T, 3, 3>;
  template <typename U>
  constexpr auto operator/(const U scalar) const noexcept -> matrix_t<T, 3, 3>;
  template <typename U>
  constexpr auto operator*=(const U scalar) noexcept -> matrix_t<T, 3, 3>&;
  template <typename U>
  constexpr auto operator/=(const U scalar) noexcept -> matrix_t<T, 3, 3>&;

  constexpr auto operator*(const matrix_t<T, 3, 3>& rhs) const noexcept -> matrix_t<T, 3, 3>;
  constexpr auto operator+(const matrix_t<T, 3, 3>& rhs) const noexcept -> matrix_t<T, 3, 3>;
  constexpr auto operator-(const matrix_t<T, 3, 3>& rhs) const noexcept -> matrix_t<T, 3, 3>;
  constexpr auto operator*=(const matrix_t<T, 3, 3>& rhs) noexcept -> matrix_t<T, 3, 3>&;
  constexpr auto operator+=(const matrix_t<T, 3, 3>& rhs) noexcept -> matrix_t<T, 3, 3>&;
  constexpr auto operator-=(const matrix_t<T, 3, 3>& rhs) noexcept -> matrix_t<T, 3, 3>&;

  constexpr auto operator[](std::size_t i) noexcept -> T*;
  constexpr auto operator[](std::size_t i) const noexcept -> const T*;

  constexpr auto operator=(matrix_t<T, 3, 3>&& rhs) noexcept -> matrix_t<T, 3, 3>& = default;
  constexpr auto operator=(const matrix_t<T, 3, 3>& rhs) noexcept -> matrix_t<T, 3, 3>& = default;

private:
  std::array<std::array<T, rows>, columns> _value{};
};

} // namespace math
#include "matrix3x3.inl"
