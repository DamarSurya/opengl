#pragma once
#include <array>
#include <cstddef>

namespace math {
template <typename T, std::size_t Tsize>
class vector_t {
public:
  using Type = T;
  static constexpr auto size = Tsize;
  constexpr vector_t() noexcept = default;
  template <typename U>
  constexpr vector_t(U value) noexcept;
  template <typename... Args>
  constexpr vector_t(Args... args) noexcept;

  constexpr vector_t( vector_t<T, Tsize>&& rhs) noexcept = default;
  constexpr vector_t(const vector_t<T, Tsize>& rhs) noexcept = default;


  template <typename U>
  constexpr auto operator*(U scalar) const noexcept -> vector_t<T, Tsize>;
  template <typename U>
  constexpr auto operator/(U scalar) const noexcept -> vector_t<T, Tsize>;
  template <typename U>
  constexpr auto operator*=(U scalar) noexcept -> vector_t<T, Tsize>&;
  template <typename U>
  constexpr auto operator/=(U scalar) noexcept -> vector_t<T, Tsize>&;

  constexpr auto operator*(const vector_t<T, Tsize>& rhs) const noexcept -> vector_t<T, Tsize>;
  constexpr auto operator/(const vector_t<T, Tsize>& rhs) const noexcept -> vector_t<T, Tsize>;
  constexpr auto operator+(const vector_t<T, Tsize>& rhs) const noexcept -> vector_t<T, Tsize>;
  constexpr auto operator-(const vector_t<T, Tsize>& rhs) const noexcept -> vector_t<T, Tsize>;
  constexpr auto operator*=(const vector_t<T, Tsize>& rhs) noexcept -> vector_t<T, Tsize>&;
  constexpr auto operator/=(const vector_t<T, Tsize>& rhs) noexcept -> vector_t<T, Tsize>&;
  constexpr auto operator+=(const vector_t<T, Tsize>& rhs) noexcept -> vector_t<T, Tsize>&;
  constexpr auto operator-=(const vector_t<T, Tsize>& rhs) noexcept -> vector_t<T, Tsize>&;

  constexpr auto operator=( vector_t<T, Tsize>&& rhs) noexcept -> vector_t& = default;
  constexpr auto operator=(const vector_t<T, Tsize>& rhs) noexcept -> vector_t& = default;

  constexpr auto operator[](std::size_t i) noexcept -> T&;
  constexpr auto operator[](std::size_t i) const noexcept -> const T&;

private:
  std::array<T, Tsize> _value{};
};
template <typename T, std::size_t Tsize, typename U>
constexpr auto operator*(U scalar, const vector_t<T, Tsize>& vec) noexcept -> vector_t<T, Tsize>;
template <typename T, std::size_t Tsize, typename U>
constexpr auto operator/(U scalar, const vector_t<T, Tsize>& vec) noexcept -> vector_t<T, Tsize>;

} // namespace math
#include "vector_template.inl"
