#pragma once
#include "vector_template.hpp"

namespace math {
using vector2 = vector_t<float, 2>;
using dvector2 = vector_t<double, 2>;
using ivector2 = vector_t<int, 2>;
using uivector2 = vector_t<unsigned int, 2>;

template <typename T>
class vector_t<T, 2> {
public:
  using Type = T;
  static constexpr std::size_t size = 2;

  union {
    struct {
      T x{}, y{}; 
    };
  };

  constexpr vector_t() noexcept = default;
  template <typename U>
  constexpr vector_t(U value) noexcept;
  template <typename X, typename Y>
  constexpr vector_t(X p_x, Y p_y) noexcept;

  constexpr vector_t(vector_t<T, 2>&& rhs) noexcept = default;
  constexpr vector_t(const vector_t<T, 2>& rhs) noexcept = default;

  template <typename U>
  constexpr auto operator*(U scalar) const noexcept -> vector_t<T, 2>;
  template <typename U>
  constexpr auto operator/(U scalar) const noexcept -> vector_t<T, 2>;
  template <typename U>
  constexpr auto operator*=(U scalar) noexcept -> vector_t<T, 2>&;
  template <typename U>
  constexpr auto operator/=(U scalar) noexcept -> vector_t<T, 2>&;

  constexpr auto operator*(const vector_t<T, 2>& rhs) const noexcept -> vector_t<T, 2>;
  constexpr auto operator/(const vector_t<T, 2>& rhs) const noexcept -> vector_t<T, 2>;
  constexpr auto operator+(const vector_t<T, 2>& rhs) const noexcept -> vector_t<T, 2>;
  constexpr auto operator-(const vector_t<T, 2>& rhs) const noexcept -> vector_t<T, 2>;
  constexpr auto operator*=(const vector_t<T, 2>& rhs) noexcept -> vector_t<T, 2>&;
  constexpr auto operator/=(const vector_t<T, 2>& rhs) noexcept -> vector_t<T, 2>&;
  constexpr auto operator+=(const vector_t<T, 2>& rhs) noexcept -> vector_t<T, 2>&;
  constexpr auto operator-=(const vector_t<T, 2>& rhs) noexcept -> vector_t<T, 2>&;

  constexpr auto operator=(vector_t<T, 2>&& rhs) noexcept -> vector_t& = default;
  constexpr auto operator=(const vector_t<T, 2>& rhs) noexcept -> vector_t& = default;

  constexpr auto operator[](std::size_t i) noexcept -> T&;
  constexpr auto operator[](std::size_t i) const noexcept -> const T&;
};

} // namespace math
#include "vector2.inl"
