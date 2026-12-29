#include "vector4.inl"

namespace math {
template <typename T>
template <typename U>
constexpr vector_t<T, 4>::vector_t(U value) noexcept {
  this->x = static_cast<T>(value);
  this->y = static_cast<T>(value);
  this->z = static_cast<T>(value);
  this->w = static_cast<T>(value);
}
template <typename T>
template <typename X, typename Y, typename Z, typename W>
constexpr vector_t<T, 4>::vector_t(X p_x, Y p_y, Z p_z, W p_w) noexcept {
  this->x = static_cast<T>(p_x);
  this->y = static_cast<T>(p_y);
  this->z = static_cast<T>(p_z);
  this->w = static_cast<T>(p_w);
}
template <typename T>
template <typename W>
constexpr vector_t<T, 4>::vector_t(const vector_t<T, 3>& vec, W p_w) {
  this->x = vec[0];
  this->y = vec[1];
  this->z = vec[2];
  this->w = static_cast<T>(p_w);
}
template <typename T>
template <typename Z, typename W>
constexpr vector_t<T, 4>::vector_t(const vector_t<T, 2>& vec, Z p_z, W p_w) {
  this->x = vec[0];
  this->y = vec[1];
  this->z = static_cast<T>(p_z);
  this->w = static_cast<T>(p_w);
}

template <typename T>
template <typename U>
constexpr auto vector_t<T, 4>::operator*(U scalar) const noexcept -> vector_t<T, 4> {
  vector_t<T, size> res;
  res.x = this->x * static_cast<T>(scalar);
  res.y = this->y * static_cast<T>(scalar);
  res.z = this->z * static_cast<T>(scalar);
  res.w = this->w * static_cast<T>(scalar);
  return res;
}
template <typename T>
template <typename U>
constexpr auto vector_t<T, 4>::operator/(U scalar) const noexcept -> vector_t<T, 4> {
  vector_t<T, size> res;
  res.x = this->x / static_cast<T>(scalar);
  res.y = this->y / static_cast<T>(scalar);
  res.z = this->z / static_cast<T>(scalar);
  res.w = this->w / static_cast<T>(scalar);
  return res;
}
template <typename T>
template <typename U>
constexpr auto vector_t<T, 4>::operator*=(U scalar) noexcept -> vector_t<T, 4>& {
  this->x *= static_cast<T>(scalar);
  this->y *= static_cast<T>(scalar);
  this->z *= static_cast<T>(scalar);
  this->w *= static_cast<T>(scalar);
  return *this;
}
template <typename T>
template <typename U>
constexpr auto vector_t<T, 4>::operator/=(U scalar) noexcept -> vector_t<T, 4>& {
  this->x /= static_cast<T>(scalar);
  this->y /= static_cast<T>(scalar);
  this->z /= static_cast<T>(scalar);
  this->w /= static_cast<T>(scalar);
  return *this;
}

template <typename T>
constexpr auto vector_t<T, 4>::operator*(const vector_t<T, 4>& rhs) const noexcept -> vector_t<T, 4> {
  vector_t<T, size> res;
  res.x = this->x * rhs.x;
  res.y = this->y * rhs.y;
  res.z = this->z * rhs.z;
  res.w = this->w * rhs.w;
  return res;
}
template <typename T>
constexpr auto vector_t<T, 4>::operator/(const vector_t<T, 4>& rhs) const noexcept -> vector_t<T, 4> {
  vector_t<T, size> res;
  res.x = this->x / rhs.x;
  res.y = this->y / rhs.y;
  res.z = this->z / rhs.z;
  res.w = this->w / rhs.w;
  return res;
}
template <typename T>
constexpr auto vector_t<T, 4>::operator+(const vector_t<T, 4>& rhs) const noexcept -> vector_t<T, 4> {
  vector_t<T, size> res;
  res.x = this->x + rhs.x;
  res.y = this->y + rhs.y;
  res.z = this->z + rhs.z;
  res.w = this->w + rhs.w;
  return res;
}
template <typename T>
constexpr auto vector_t<T, 4>::operator-(const vector_t<T, 4>& rhs) const noexcept -> vector_t<T, 4> {
  vector_t<T, size> res;
  res.x = this->x - rhs.x;
  res.y = this->y - rhs.y;
  res.z = this->z - rhs.z;
  res.w = this->w - rhs.w;
  return res;
}
template <typename T>
constexpr auto vector_t<T, 4>::operator*=(const vector_t<T, 4>& rhs) noexcept -> vector_t<T, 4>& {
  this->x *= rhs.x;
  this->y *= rhs.y;
  this->z *= rhs.z;
  this->w *= rhs.w;
  return *this;
}
template <typename T>
constexpr auto vector_t<T, 4>::operator/=(const vector_t<T, 4>& rhs) noexcept -> vector_t<T, 4>& {
  this->x /= rhs.x;
  this->y /= rhs.y;
  this->z /= rhs.z;
  this->w /= rhs.w;
  return *this;
}
template <typename T>
constexpr auto vector_t<T, 4>::operator+=(const vector_t<T, 4>& rhs) noexcept -> vector_t<T, 4>& {
  this->x += rhs.x;
  this->y += rhs.y;
  this->z += rhs.z;
  this->w += rhs.w;
  return *this;
}
template <typename T>
constexpr auto vector_t<T, 4>::operator-=(const vector_t<T, 4>& rhs) noexcept -> vector_t<T, 4>& {
  this->x -= rhs.x;
  this->y -= rhs.y;
  this->z -= rhs.z;
  this->w -= rhs.w;
  return *this;
}

template <typename T>
constexpr auto vector_t<T, 4>::operator[](std::size_t i) noexcept -> T& {
  assert(i < size);
  switch (i) {
  case 0:
    return this->x;
  case 1:
    return this->y;
  case 2:
    return this->z;
  case 3:
    return this->w;
  }
  return this->x;
}
template <typename T>
constexpr auto vector_t<T, 4>::operator[](std::size_t i) const noexcept -> const T& {
  assert(i < size);
  switch (i) {
  case 0:
    return this->x;
  case 1:
    return this->y;
  case 2:
    return this->z;
  case 3:
    return this->w;
  }
  return this->x;
}

} // namespace math
