#pragma once
#include <array>
#include <cstddef>
#include <type_traits>

namespace math {
template <typename T, std::size_t Trows, std::size_t Tcols>
class matrix_t {
public:
  static_assert(std::is_arithmetic_v<T>);
  static_assert(Trows > 0 && Tcols > 0);
  using type = T;
  static constexpr std::size_t rows = Trows;
  static constexpr std::size_t columns = Tcols;
  static constexpr std::size_t size = rows * columns;

  constexpr matrix_t() noexcept = default;
  template <typename U>
  explicit constexpr matrix_t(U v) noexcept;
  template <typename... Args>
  explicit constexpr matrix_t(Args... args) noexcept;

  constexpr matrix_t(matrix_t<T, Trows, Tcols>&& rhs) noexcept = default;
  constexpr matrix_t(const matrix_t<T, Trows, Tcols>& rhs) noexcept = default;

  constexpr auto swap(matrix_t<T, Trows, Tcols>& rhs) noexcept -> void;

  template <typename U>
  constexpr auto operator*(const U scalar) const noexcept -> matrix_t<T, Trows, Tcols>;
  template <typename U>
  constexpr auto operator/(const U scalar) const noexcept -> matrix_t<T, Trows, Tcols>;
  template <typename U>
  constexpr auto operator*=(const U scalar) noexcept -> matrix_t<T, Trows, Tcols>&;
  template <typename U>
  constexpr auto operator/=(const U scalar) noexcept -> matrix_t<T, Trows, Tcols>&;

  constexpr auto operator*(const matrix_t<T, Trows, Tcols>& rhs) const noexcept -> matrix_t<T, Trows, Tcols>;
  constexpr auto operator+(const matrix_t<T, Trows, Tcols>& rhs) const noexcept -> matrix_t<T, Trows, Tcols>;
  constexpr auto operator-(const matrix_t<T, Trows, Tcols>& rhs) const noexcept -> matrix_t<T, Trows, Tcols>;
  constexpr auto operator*=(const matrix_t<T, Trows, Tcols>& rhs) noexcept -> matrix_t<T, Trows, Tcols>&;
  constexpr auto operator+=(const matrix_t<T, Trows, Tcols>& rhs) noexcept -> matrix_t<T, Trows, Tcols>&;
  constexpr auto operator-=(const matrix_t<T, Trows, Tcols>& rhs) noexcept -> matrix_t<T, Trows, Tcols>&;

  constexpr auto operator[](std::size_t i) noexcept -> T*;
  constexpr auto operator[](std::size_t i) const noexcept -> const T*;

  constexpr auto operator=(matrix_t<T, Trows, Tcols>&& rhs) noexcept -> matrix_t<T, Trows, Tcols>& = default;
  constexpr auto operator=(const matrix_t<T, Trows, Tcols>& rhs) noexcept -> matrix_t<T, Trows, Tcols>& = default;

private:
  std::array<std::array<T, Tcols>, Trows> _value{};
};

template <typename T, std::size_t Trows, std::size_t Tcols, typename U>
constexpr auto operator*(const U scalar, const matrix_t<T, Trows, Tcols>& mat) noexcept -> matrix_t<T, Trows, Tcols>;
template <typename T, std::size_t Trows, std::size_t Tcols, typename U>
constexpr auto operator/(const U scalar, const matrix_t<T, Trows, Tcols>& mat) noexcept -> matrix_t<T, Trows, Tcols>;

} // namespace math
#include "matrix_template.inl"
