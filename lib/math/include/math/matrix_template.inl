#include "matrix_template.hpp"
#include <cassert>
#include <cmath>

namespace math {
template <typename T, std::size_t Trows, std::size_t Tcols>
template <typename U>
constexpr matrix_t<T, Trows, Tcols>::matrix_t(U v) noexcept {
  for (std::size_t i{}; i < std::min(Trows, Tcols); ++i) {
    this->_value[i][i] = static_cast<T>(v);
  }
}
template <typename T, std::size_t Trows, std::size_t Tcols>
template <typename... Args>
constexpr matrix_t<T, Trows, Tcols>::matrix_t(Args... args) noexcept {
  T value[] = {args...};
  static_assert(sizeof...(args) == Trows * Tcols);
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      this->_value[i][j] = value[j + i * Tcols];
    }
  }
}

template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto matrix_t<T, Trows, Tcols>::swap(matrix_t<T, Trows, Tcols>& rhs) noexcept -> void {
  this->_value.swap(rhs._value);
}

template <typename T, std::size_t Trows, std::size_t Tcols>
template <typename U>
constexpr auto matrix_t<T, Trows, Tcols>::operator*(const U scalar) const noexcept -> matrix_t<T, Trows, Tcols> {
  auto res = matrix_t<T, Trows, Tcols>();
  T v = static_cast<T>(scalar);
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      res[i][j] = this->_value[i][j] * v;
    }
  }
  return res;
}
template <typename T, std::size_t Trows, std::size_t Tcols>
template <typename U>
constexpr auto matrix_t<T, Trows, Tcols>::operator/(const U scalar) const noexcept -> matrix_t<T, Trows, Tcols> {
  auto res = matrix_t<T, Trows, Tcols>();
  T v = static_cast<T>(scalar);
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      res[i][j] = this->_value[i][j] / v;
    }
  }
  return res;
}
template <typename T, std::size_t Trows, std::size_t Tcols>
template <typename U>
constexpr auto matrix_t<T, Trows, Tcols>::operator*=(const U scalar) noexcept -> matrix_t<T, Trows, Tcols>& {
  T v = static_cast<T>(scalar);
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      this->_value[i][j] *= v;
    }
  }
  return *this;
}
template <typename T, std::size_t Trows, std::size_t Tcols>
template <typename U>
constexpr auto matrix_t<T, Trows, Tcols>::operator/=(const U scalar) noexcept -> matrix_t<T, Trows, Tcols>& {
  T v = static_cast<T>(scalar);
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      this->_value[i][j] /= v;
    }
  }
  return *this;
}

template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto matrix_t<T, Trows, Tcols>::operator*(const matrix_t<T, Trows, Tcols>& rhs) const noexcept -> matrix_t<T, Trows, Tcols> {
  auto res = matrix_t<T, Trows, Tcols>();
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      T sum{};
      for (std::size_t k{}; k < Trows; ++k) {
        sum += this->_value[i][k] * rhs[k][j];
      }
      res[i][j] = sum;
    }
  }
  return res;
}
template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto matrix_t<T, Trows, Tcols>::operator+(const matrix_t<T, Trows, Tcols>& rhs) const noexcept -> matrix_t<T, Trows, Tcols> {
  auto res = matrix_t<T, Trows, Tcols>();
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      res[i][j] = this->_value[i][j] + rhs[i][j];
    }
  }
  return res;
}
template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto matrix_t<T, Trows, Tcols>::operator-(const matrix_t<T, Trows, Tcols>& rhs) const noexcept -> matrix_t<T, Trows, Tcols> {
  auto res = matrix_t<T, Trows, Tcols>();
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      res[i][j] = this->_value[i][j] - rhs[i][j];
    }
  }
  return res;
}

template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto matrix_t<T, Trows, Tcols>::operator*=(const matrix_t<T, Trows, Tcols>& rhs) noexcept -> matrix_t<T, Trows, Tcols>& {
  matrix_t<T, Trows, Tcols> res;
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      T sum{};
      for (std::size_t k{}; k < Trows; ++k) {
        sum += this->_value[i][k] * rhs[k][j];
      }
      res[i][j] = sum;
    }
  }
  this->_value.swap(res._value);
  return *this;
}
template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto matrix_t<T, Trows, Tcols>::operator+=(const matrix_t<T, Trows, Tcols>& rhs) noexcept -> matrix_t<T, Trows, Tcols>& {
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      this->_value[i][j] += rhs[i][j];
    }
  }
  return *this;
}
template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto matrix_t<T, Trows, Tcols>::operator-=(const matrix_t<T, Trows, Tcols>& rhs) noexcept -> matrix_t<T, Trows, Tcols>& {
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      this->_value[i][j] -= rhs[i][j];
    }
  }
  return *this;
}

template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto matrix_t<T, Trows, Tcols>::operator[](std::size_t i) noexcept -> T* {
  assert(i < Trows);
  return this->_value[i].data();
}
template <typename T, std::size_t Trows, std::size_t Tcols>
constexpr auto matrix_t<T, Trows, Tcols>::operator[](std::size_t i) const noexcept -> const T* {
  assert(i < Trows);
  return this->_value[i].data();
}

template <typename T, std::size_t Trows, std::size_t Tcols, typename U>
constexpr auto operator*(const U scalar, const matrix_t<T, Trows, Tcols>& mat) noexcept -> matrix_t<T, Trows, Tcols> {
  auto res = matrix_t<T, Trows, Tcols>();
  T v = static_cast<T>(scalar);
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      res[i][j] = mat[i][j] * v;
    }
  }
  return res;
}
template <typename T, std::size_t Trows, std::size_t Tcols, typename U>
constexpr auto operator/(const U scalar, const matrix_t<T, Trows, Tcols>& mat) noexcept -> matrix_t<T, Trows, Tcols> {
  auto res = matrix_t<T, Trows, Tcols>();
  T v = static_cast<T>(scalar);
  for (std::size_t i{}; i < Trows; ++i) {
    for (std::size_t j{}; j < Tcols; ++j) {
      res[i][j] = mat[i][j] / v;
    }
  }
  return res;
}

} // namespace math
