#include "vector_template.hpp"
#include <cassert>
#include <cmath>

namespace math {
template <typename T, std::size_t Tsize>
template <typename U>
constexpr vector_t<T, Tsize>:: vector_t(U value) noexcept {
  T v = static_cast<T>(value);
  for (std::size_t i{}; i < Tsize; ++i) {
    this->_value[i] = v;
  }
}
template <typename T, std::size_t Tsize>
template <typename... Args>
constexpr vector_t<T, Tsize>:: vector_t(Args... args) noexcept {
  static_assert(sizeof...(args) == Tsize);
  T value[] = {args...};
  for (std::size_t i{}; i < Tsize; ++i) {
    this->_value[i] = value[i];
  }
}


template <typename T, std::size_t Tsize>
template <typename U>
constexpr auto vector_t<T, Tsize>::operator*(U scalar) const noexcept -> vector_t<T, Tsize> {
  auto res = vector_t<T, Tsize>();
  auto s = static_cast<T>(scalar);
  for (std::size_t i{}; i < Tsize; ++i) {
    res[i] = this->_value[i] * s;
  }
  return res;
}
template <typename T, std::size_t Tsize>
template <typename U>
constexpr auto vector_t<T, Tsize>::operator/(U scalar) const noexcept -> vector_t<T, Tsize> {
  auto res = vector_t<T, Tsize>();
  auto s = static_cast<T>(scalar);
  for (std::size_t i{}; i < Tsize; ++i) {
    res[i] = this->_value[i] / s;
  }
  return res;
}
template <typename T, std::size_t Tsize>
template <typename U>
constexpr auto vector_t<T, Tsize>::operator*=(U scalar) noexcept -> vector_t<T, Tsize>& {
  auto s = static_cast<T>(scalar);
  for (std::size_t i{}; i < Tsize; ++i) {
    this->_value[i] *= s;
  }
  return *this;
}

template <typename T, std::size_t Tsize>
template <typename U>
constexpr auto vector_t<T, Tsize>::operator/=(U scalar) noexcept -> vector_t<T, Tsize>& {
  auto s = static_cast<T>(scalar);
  for (std::size_t i{}; i < Tsize; ++i) {
    this->_value[i] /= s;
  }
  return *this;
}

template <typename T, std::size_t Tsize>
constexpr auto vector_t<T, Tsize>::operator*(const vector_t<T, Tsize>& rhs) const noexcept -> vector_t<T, Tsize> {
  auto res = vector_t<T, Tsize>();
  for (std::size_t i{}; i < Tsize; ++i) {
    res[i] = this->_value[i] * rhs[i];
  }
  return res;
}
template <typename T, std::size_t Tsize>
constexpr auto vector_t<T, Tsize>::operator/(const vector_t<T, Tsize>& rhs) const noexcept -> vector_t<T, Tsize> {
  auto res = vector_t<T, Tsize>();
  for (std::size_t i{}; i < Tsize; ++i) {
    res[i] = this->_value[i] / rhs[i];
  }
  return res;
}
template <typename T, std::size_t Tsize>
constexpr auto vector_t<T, Tsize>::operator+(const vector_t<T, Tsize>& rhs) const noexcept -> vector_t<T, Tsize> {
  auto res = vector_t<T, Tsize>();
  for (std::size_t i{}; i < Tsize; ++i) {
    res[i] = this->_value[i] + rhs[i];
  }
  return res;
}
template <typename T, std::size_t Tsize>
constexpr auto vector_t<T, Tsize>::operator-(const vector_t<T, Tsize>& rhs) const noexcept -> vector_t<T, Tsize> {
  auto res = vector_t<T, Tsize>();
  for (std::size_t i{}; i < Tsize; ++i) {
    res[i] = this->_value[i] - rhs[i];
  }
  return res;
}
template <typename T, std::size_t Tsize>
constexpr auto vector_t<T, Tsize>::operator*=(const vector_t<T, Tsize>& rhs) noexcept -> vector_t<T, Tsize>& {
  for (std::size_t i{}; i < Tsize; ++i) {
    this->_value[i] *= rhs[i];
  }
  return *this;
}

template <typename T, std::size_t Tsize>
constexpr auto vector_t<T, Tsize>::operator/=(const vector_t<T, Tsize>& rhs) noexcept -> vector_t<T, Tsize>& {
  for (std::size_t i{}; i < Tsize; ++i) {
    this->_value[i] /= rhs[i];
  }
  return *this;
}
template <typename T, std::size_t Tsize>
constexpr auto vector_t<T, Tsize>::operator+=(const vector_t<T, Tsize>& rhs) noexcept -> vector_t<T, Tsize>& {
  for (std::size_t i{}; i < Tsize; ++i) {
    this->_value[i] += rhs[i];
  }
  return *this;
}
template <typename T, std::size_t Tsize>
constexpr auto vector_t<T, Tsize>::operator-=(const vector_t<T, Tsize>& rhs) noexcept -> vector_t<T, Tsize>& {
  for (std::size_t i{}; i < Tsize; ++i) {
    this->_value[i] -= rhs[i];
  }
  return *this;
}
template <typename T, std::size_t Tsize>
constexpr auto vector_t<T, Tsize>::operator[](std::size_t i) noexcept -> T& {
  assert(i < Tsize);
  return this->_value[i];
}
template <typename T, std::size_t Tsize>
constexpr auto vector_t<T, Tsize>::operator[](std::size_t i) const noexcept -> const T& {
  assert(i < Tsize);
  return this->_value[i];
}
template <typename T, std::size_t Tsize, typename U>
constexpr auto operator*(U scalar, const vector_t<T, Tsize>& vec) noexcept -> vector_t<T, Tsize> {
  vector_t<T, Tsize> res;
  T s = static_cast<T>(scalar);
  for (std::size_t i{}; i < Tsize; ++i) {
    res[i] = s * vec[i];
  }
  return res;
}
template <typename T, std::size_t Tsize, typename U>
constexpr auto operator/(U scalar, const vector_t<T, Tsize>& vec) noexcept -> vector_t<T, Tsize> {
  vector_t<T, Tsize> res;
  T s = static_cast<T>(scalar);
  for (std::size_t i{}; i < Tsize; ++i) {
    res[i] = s / vec[i];
  }
  return res; 
}


} // namespace math
