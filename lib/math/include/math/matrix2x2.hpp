#pragma once
#include "matrix_template.hpp"

namespace math {
using matrix2 = matrix_t<float, 2, 2>;
using dmatrix2 = matrix_t<double, 2, 2>;
using imatrix2 = matrix_t<int, 2, 2>;
using uimatrix2 = matrix_t<unsigned int, 2, 2>;

template <typename T>
class matrix_t<T, 2, 2> {
public:
  static_assert(std::is_arithmetic_v<T>);
  using type = T;
  static constexpr std::size_t rows = 2;
  static constexpr std::size_t columns = 2;
  static constexpr std::size_t size = rows * columns;

  constexpr matrix_t() noexcept = default;
  template <typename U>
  explicit constexpr matrix_t(U v) noexcept;
  template <typename X0, typename Y0,
            typename X1, typename Y1>
  explicit constexpr matrix_t(X0 x0, Y0 y0,
                              X1 x1, Y1 y1) noexcept;
  
  constexpr matrix_t(matrix_t<T, 2, 2>&& rhs) noexcept = default;
  constexpr matrix_t(const matrix_t<T, 2, 2>& rhs) noexcept = default;

  constexpr auto swap(matrix_t<T, 2, 2>& rhs) noexcept -> void;

  template <typename U>
  constexpr auto operator*(const U scalar) const noexcept -> matrix_t<T, 2, 2>;
  template <typename U>
  constexpr auto operator/(const U scalar) const noexcept -> matrix_t<T, 2, 2>;
  template <typename U>
  constexpr auto operator*=(const U scalar) noexcept -> matrix_t<T, 2, 2>&;
  template <typename U>
  constexpr auto operator/=(const U scalar) noexcept -> matrix_t<T, 2, 2>&;

  constexpr auto operator*(const matrix_t<T, 2, 2>& rhs) const noexcept -> matrix_t<T, 2, 2>;
  constexpr auto operator+(const matrix_t<T, 2, 2>& rhs) const noexcept -> matrix_t<T, 2, 2>;
  constexpr auto operator-(const matrix_t<T, 2, 2>& rhs) const noexcept -> matrix_t<T, 2, 2>;
  constexpr auto operator*=(const matrix_t<T, 2, 2>& rhs) noexcept -> matrix_t<T, 2, 2>&;
  constexpr auto operator+=(const matrix_t<T, 2, 2>& rhs) noexcept -> matrix_t<T, 2, 2>&;
  constexpr auto operator-=(const matrix_t<T, 2, 2>& rhs) noexcept -> matrix_t<T, 2, 2>&;

  constexpr auto operator[](std::size_t i) noexcept -> T*;
  constexpr auto operator[](std::size_t i) const noexcept -> const T*;

  constexpr auto operator=(matrix_t<T, 2, 2>&& rhs) noexcept -> matrix_t<T, 2, 2>& = default;
  constexpr auto operator=(const matrix_t<T, 2, 2>& rhs) noexcept -> matrix_t<T, 2, 2>& = default;

private:
  std::array<std::array<T, rows>, columns> _value{};
};

} // namespace math
#include "matrix2x2.inl"
