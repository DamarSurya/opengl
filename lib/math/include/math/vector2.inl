#include "vector2.hpp"

namespace math {
template <typename T>
template <typename U>
constexpr vector_t<T, 2>::vector_t(U value) noexcept {
  this->x = static_cast<T>(value);
  this->y = static_cast<T>(value);
}
template <typename T>
template <typename X, typename Y>
constexpr vector_t<T, 2>::vector_t(X p_x, Y p_y) noexcept {
  this->x = static_cast<T>(p_x);
  this->y = static_cast<T>(p_y);
}

template <typename T>
template <typename U>
constexpr auto vector_t<T, 2>::operator*(U scalar) const noexcept -> vector_t<T, 2> {
  vector_t<T, size> res;
  res.x = this->x * static_cast<T>(scalar);
  res.y = this->y * static_cast<T>(scalar);
  return res;
}
template <typename T>
template <typename U>
constexpr auto vector_t<T, 2>::operator/(U scalar) const noexcept -> vector_t<T, 2> {
  vector_t<T, size> res;
  res.x = this->x / static_cast<T>(scalar);
  res.y = this->y / static_cast<T>(scalar);
  return res;
}
template <typename T>
template <typename U>
constexpr auto vector_t<T, 2>::operator*=(U scalar) noexcept -> vector_t<T, 2>& {
  this->x *= static_cast<T>(scalar);
  this->y *= static_cast<T>(scalar);
  return *this;
}
template <typename T>
template <typename U>
constexpr auto vector_t<T, 2>::operator/=(U scalar) noexcept -> vector_t<T, 2>& {
  this->x /= static_cast<T>(scalar);
  this->y /= static_cast<T>(scalar);
  return *this;
}

template <typename T>
constexpr auto vector_t<T, 2>::operator*(const vector_t<T, 2>& rhs) const noexcept -> vector_t<T, 2> {
  vector_t<T, size> res;
  res.x = this->x * rhs.x;
  res.y = this->y * rhs.y;
  return res;
}
template <typename T>
constexpr auto vector_t<T, 2>::operator/(const vector_t<T, 2>& rhs) const noexcept -> vector_t<T, 2> {
  vector_t<T, size> res;
  res.x = this->x / rhs.x;
  res.y = this->y / rhs.y;
  return res;
}
template <typename T>
constexpr auto vector_t<T, 2>::operator+(const vector_t<T, 2>& rhs) const noexcept -> vector_t<T, 2> {
  vector_t<T, size> res;
  res.x = this->x + rhs.x;
  res.y = this->y + rhs.y;
  return res;
}
template <typename T>
constexpr auto vector_t<T, 2>::operator-(const vector_t<T, 2>& rhs) const noexcept -> vector_t<T, 2> {
  vector_t<T, size> res;
  res.x = this->x - rhs.x;
  res.y = this->y - rhs.y;
  return res;
}
template <typename T>
constexpr auto vector_t<T, 2>::operator*=(const vector_t<T, 2>& rhs) noexcept -> vector_t<T, 2>& {
  this->x *= rhs.x;
  this->y *= rhs.y;
  return *this;
}
template <typename T>
constexpr auto vector_t<T, 2>::operator/=(const vector_t<T, 2>& rhs) noexcept -> vector_t<T, 2>& {
  this->x /= rhs.x;
  this->y /= rhs.y;
  return *this;
}
template <typename T>
constexpr auto vector_t<T, 2>::operator+=(const vector_t<T, 2>& rhs) noexcept -> vector_t<T, 2>& {
  this->x += rhs.x;
  this->y += rhs.y;
  return *this;
}
template <typename T>
constexpr auto vector_t<T, 2>::operator-=(const vector_t<T, 2>& rhs) noexcept -> vector_t<T, 2>& {
  this->x -= rhs.x;
  this->y -= rhs.y;
  return *this;
}

template <typename T>
constexpr auto vector_t<T, 2>::operator[](std::size_t i) noexcept -> T& {
  assert(i < size);
  switch (i) {
  case 0:
    return this->x;
  case 1:
    return this->y;
  }
  return this->x;
}
template <typename T>
constexpr auto vector_t<T, 2>::operator[](std::size_t i) const noexcept -> const T& {
  assert(i < size);
  switch (i) {
  case 0:
    return this->x;
  case 1:
    return this->y;
  }
  return this->x;
}

} // namespace math
