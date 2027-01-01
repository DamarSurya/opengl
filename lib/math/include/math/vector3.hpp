#pragma once
#include "vector_template.hpp"

namespace math {
using vector3 = vector_t<float, 3>;
using dvector3 = vector_t<double, 3>;
using ivector3 = vector_t<int, 3>;
using uivector3 = vector_t<unsigned int, 3>;

template <typename T>
class vector_t<T, 3> {
public:
  using Type = T;
  static constexpr std::size_t size = 3;

  union {
    struct {
      T x{}, y{}, z{};
    };
  };

  constexpr vector_t() noexcept = default;
  template <typename U>
  explicit constexpr vector_t(U value) noexcept;
  template <typename X, typename Y, typename Z>
  constexpr vector_t(X p_x, Y p_y, Z p_z) noexcept;
  template <typename Z>
  constexpr vector_t(const vector_t<T, 2>& vec, Z p_z);

  constexpr vector_t(vector_t<T, 3>&& rhs) noexcept = default;
  constexpr vector_t(const vector_t<T, 3>& rhs) noexcept = default;

  template <typename U>
  constexpr auto operator*(U scalar) const noexcept -> vector_t<T, 3>;
  template <typename U>
  constexpr auto operator/(U scalar) const noexcept -> vector_t<T, 3>;
  template <typename U>
  constexpr auto operator*=(U scalar) noexcept -> vector_t<T, 3>&;
  template <typename U>
  constexpr auto operator/=(U scalar) noexcept -> vector_t<T, 3>&;

  constexpr auto operator*(const vector_t<T, 3>& rhs) const noexcept -> vector_t<T, 3>;
  constexpr auto operator/(const vector_t<T, 3>& rhs) const noexcept -> vector_t<T, 3>;
  constexpr auto operator+(const vector_t<T, 3>& rhs) const noexcept -> vector_t<T, 3>;
  constexpr auto operator-(const vector_t<T, 3>& rhs) const noexcept -> vector_t<T, 3>;
  constexpr auto operator*=(const vector_t<T, 3>& rhs) noexcept -> vector_t<T, 3>&;
  constexpr auto operator/=(const vector_t<T, 3>& rhs) noexcept -> vector_t<T, 3>&;
  constexpr auto operator+=(const vector_t<T, 3>& rhs) noexcept -> vector_t<T, 3>&;
  constexpr auto operator-=(const vector_t<T, 3>& rhs) noexcept -> vector_t<T, 3>&;

  constexpr auto operator=(vector_t<T, 3>&& rhs) noexcept -> vector_t& = default;
  constexpr auto operator=(const vector_t<T, 3>& rhs) noexcept -> vector_t& = default;

  constexpr auto operator[](std::size_t i) noexcept -> T&;
  constexpr auto operator[](std::size_t i) const noexcept -> const T&;
};

} // namespace math
#include "vector3.inl"
