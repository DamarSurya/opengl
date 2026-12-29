#include "quaternion_template.hpp"

namespace math {

template <typename T>
template <typename A, typename I, typename J, typename K>
constexpr quaternion_t<T>::quaternion_t(A p_a, I p_i, J p_j, K p_k) noexcept {
  this->a = static_cast<T>(p_a);
  this->i = static_cast<T>(p_i);
  this->j = static_cast<T>(p_j);
  this->k = static_cast<T>(p_k);
}

template <typename T>
template <typename A>
constexpr quaternion_t<T>::quaternion_t(const vector_t<T, 3>& vec, A p_a) noexcept {
  this->i = vec.x;
  this->j = vec.y;
  this->k = vec.z;
  this->a = static_cast<T>(p_a);
}

template <typename T>
template <typename U>
inline auto quaternion_t<T>::operator*(const U scalar) const noexcept -> quaternion_t<T> {
  const auto s = static_cast<T>(scalar);
  return quaternion_t{this->a * s, this->i * s, this->j * s, this->k * s};
}
template <typename T>
template <typename U>
inline auto quaternion_t<T>::operator/(const U scalar) const noexcept -> quaternion_t<T> {
  const auto s = static_cast<T>(scalar);
  return quaternion_t{this->a / s, this->i / s, this->j / s, this->k / s};
}
template <typename T>
template <typename U>
inline auto quaternion_t<T>::operator*=(const U scalar) noexcept -> quaternion_t<T>& {
  *this = *this * scalar;
  return *this;
}
template <typename T>
template <typename U>
inline auto quaternion_t<T>::operator/=(const U scalar) noexcept -> quaternion_t<T>& {
  *this = *this / scalar;
  return *this;
}

template <typename T>
constexpr auto quaternion_t<T>::operator*(const quaternion_t<T>& rhs) const noexcept -> quaternion_t<T> {
  return quaternion_t<T>{
      a * rhs.a - i * rhs.i - j * rhs.j - k * rhs.k,
      a * rhs.i + i * rhs.a + j * rhs.k - k * rhs.j,
      a * rhs.j - i * rhs.k + j * rhs.a + k * rhs.i,
      a * rhs.k + i * rhs.j - j * rhs.i + k * rhs.a,
  };
}

template <typename T>
constexpr auto quaternion_t<T>::operator*=(const quaternion_t<T>& rhs) noexcept -> quaternion_t<T>& {
  *this = *this * rhs;
  return *this;
}

template <typename T>
constexpr auto quaternion_t<T>::operator+=(const quaternion_t<T>& rhs) noexcept -> quaternion_t<T>& {
  a += rhs.a;
  i += rhs.i;
  j += rhs.j;
  k += rhs.k;
  return *this;
}

template <typename T>
constexpr auto quaternion_t<T>::operator-=(const quaternion_t<T>& rhs) noexcept -> quaternion_t<T>& {
  a -= rhs.a;
  i -= rhs.i;
  j -= rhs.j;
  k -= rhs.k;
  return *this;
}

template <typename T>
constexpr auto quaternion_t<T>::operator+(const quaternion_t<T>& rhs) const noexcept -> quaternion_t<T> {
  quaternion_t<T> result(*this);
  result += rhs;
  return result;
}

template <typename T>
constexpr auto quaternion_t<T>::operator-(const quaternion_t<T>& rhs) const noexcept -> quaternion_t<T> {
  quaternion_t<T> result(*this);
  result -= rhs;
  return result;
}

template <typename T>
constexpr auto quaternion_t<T>::operator[](std::size_t i) & noexcept -> T& {
  assert(i < size);
  switch (i) {
  case 0:
    return this->a;
  case 1:
    return this->i;
  case 2:
    return this->j;
  case 3:
    return this->k;
  }
  return this->a;
}
template <typename T>
constexpr auto quaternion_t<T>::operator[](std::size_t i) const& noexcept -> const T& {
  assert(i < size);
  switch (i) {
  case 0:
    return this->a;
  case 1:
    return this->i;
  case 2:
    return this->j;
  case 3:
    return this->k;
  }
  return this->a;
}

template <typename T>
constexpr auto quaternion_t<T>::operator[](std::size_t i) const&& noexcept -> const T {
  assert(i < size);
  switch (i) {
  case 0:
    return this->a;
  case 1:
    return this->i;
  case 2:
    return this->j;
  case 3:
    return this->k;
  }
  return this->a;
}

template <typename T, typename U>
inline auto operator*(const U scalar, const quaternion_t<T>& quat) noexcept -> quaternion_t<T> {
  return quat * scalar;
}
template <typename T, typename U>
inline auto operator/(const U scalar, const quaternion_t<T>& quat) noexcept -> quaternion_t<T> {
  const auto s = static_cast<T>(scalar);
  return quaternion_t<T>{s / quat.a, s / quat.i, s / quat.j, s / quat.k};
}

} // namespace math
