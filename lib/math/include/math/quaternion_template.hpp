#pragma once
#include <cstddef>
#include <type_traits>

#include "vector3.hpp"

namespace math {
template <typename T>
class quaternion_t {
public:
  static_assert(std::is_arithmetic_v<T>);
  using Type = T;
  static constexpr std::size_t size = 4;

  union {
    struct {
      T a{}, i{}, j{}, k{};
    };
    struct {
      T w, x, y, z;
    };
  };

  constexpr quaternion_t() noexcept = default;
  template <typename A, typename I, typename J, typename K>
  constexpr quaternion_t(A p_a, I p_i, J p_j, K p_k) noexcept;
  template <typename A>
  constexpr quaternion_t(const vector_t<T, 3>& vec, A p_a) noexcept;

  constexpr quaternion_t(quaternion_t<T>&& rhs) noexcept = default;
  constexpr quaternion_t(const quaternion_t<T>& rhs) noexcept = default;

  template <typename U>
  auto operator*(const U scalar) const noexcept -> quaternion_t<T>;
  template <typename U>
  auto operator/(const U scalar) const noexcept -> quaternion_t<T>;
  template <typename U>
  auto operator*=(const U scalar) noexcept -> quaternion_t<T>&;
  template <typename U>
  auto operator/=(const U scalar) noexcept -> quaternion_t<T>&;

  constexpr auto operator*(const quaternion_t<T>& rhs) const noexcept -> quaternion_t<T>;
  constexpr auto operator+(const quaternion_t<T>& rhs) const noexcept -> quaternion_t<T>;
  constexpr auto operator-(const quaternion_t<T>& rhs) const noexcept -> quaternion_t<T>;

  constexpr auto operator*=(const quaternion_t<T>& rhs) noexcept -> quaternion_t<T>&;
  constexpr auto operator+=(const quaternion_t<T>& rhs) noexcept -> quaternion_t<T>&;
  constexpr auto operator-=(const quaternion_t<T>& rhs) noexcept -> quaternion_t<T>&;

  constexpr auto operator[](std::size_t i) & noexcept -> T&;
  constexpr auto operator[](std::size_t i) const& noexcept -> const T&;
  constexpr auto operator[](std::size_t i) const&& noexcept -> const T;

  constexpr auto operator=(quaternion_t<T>&& rhs) noexcept -> quaternion_t<T>& = default;
  constexpr auto operator=(const quaternion_t<T>& rhs) noexcept -> quaternion_t<T>& = default;

private:
};

template <typename T, typename U>
auto operator*(const U scalar, const quaternion_t<T>& quat) noexcept -> quaternion_t<T>;
template <typename T, typename U>
auto operator/(const U scalar, const quaternion_t<T>& quat) noexcept -> quaternion_t<T>;

using quaternion = quaternion_t<float>;
using dquaternion = quaternion_t<double>;

} // namespace math
#include "quaternion_template.inl"
