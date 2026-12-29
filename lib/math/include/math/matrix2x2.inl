#include "matrix2x2.hpp"

namespace math {
template <typename T>
template <typename U>
constexpr matrix_t<T, 2, 2>::matrix_t(U v) noexcept {
  for (std::size_t i{}; i < std::min(rows, columns); ++i) {
    this->_value[i][i] = static_cast<T>(v);
  }
}
template <typename T>
template <typename X0, typename Y0, typename X1, typename Y1>
constexpr matrix_t<T, 2, 2>::matrix_t(X0 x0, Y0 y0,
                                      X1 x1, Y1 y1) noexcept {
  static_assert(std::is_arithmetic_v<X0> && std::is_arithmetic_v<Y0>);
  static_assert(std::is_arithmetic_v<X1> && std::is_arithmetic_v<Y1>);

  this->_value[0][0] = static_cast<T>(x0);
  this->_value[0][1] = static_cast<T>(y0);

  this->_value[1][0] = static_cast<T>(x1);
  this->_value[1][1] = static_cast<T>(y1);
}

template <typename T>
constexpr auto matrix_t<T, 2, 2>::swap(matrix_t<T, 2, 2>& rhs) noexcept -> void {
  this->_value.swap(rhs._value);
}

template <typename T>
template <typename U>
constexpr auto matrix_t<T, 2, 2>::operator*(const U scalar) const noexcept -> matrix_t<T, 2, 2> {
  auto res = matrix_t<T, 2, 2>();
  T v = static_cast<T>(scalar);
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      res[i][j] = this->_value[i][j] * v;
    }
  }
  return res;
}
template <typename T>
template <typename U>
constexpr auto matrix_t<T, 2, 2>::operator/(const U scalar) const noexcept -> matrix_t<T, 2, 2> {
  auto res = matrix_t<T, 2, 2>();
  T v = static_cast<T>(scalar);
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      res[i][j] = this->_value[i][j] / v;
    }
  }
  return res;
}
template <typename T>
template <typename U>
constexpr auto matrix_t<T, 2, 2>::operator*=(const U scalar) noexcept -> matrix_t<T, 2, 2>& {
  T v = static_cast<T>(scalar);
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      this->_value[i][j] *= v;
    }
  }
  return *this;
}
template <typename T>
template <typename U>
constexpr auto matrix_t<T, 2, 2>::operator/=(const U scalar) noexcept -> matrix_t<T, 2, 2>& {
  T v = static_cast<T>(scalar);
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      this->_value[i][j] /= v;
    }
  }
  return *this;
}

template <typename T>
constexpr auto matrix_t<T, 2, 2>::operator*(const matrix_t<T, 2, 2>& rhs) const noexcept -> matrix_t<T, 2, 2> {
  auto res = matrix_t<T, 2, 2>();
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      T sum{};
      for (std::size_t k{}; k < rows; ++k) {
        sum += this->_value[i][k] * rhs[k][j];
      }
      res[i][j] = sum;
    }
  }
  return res;
}
template <typename T>
constexpr auto matrix_t<T, 2, 2>::operator+(const matrix_t<T, 2, 2>& rhs) const noexcept -> matrix_t<T, 2, 2> {
  auto res = matrix_t<T, 2, 2>();
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      res[i][j] = this->_value[i][j] + rhs[i][j];
    }
  }
  return res;
}
template <typename T>
constexpr auto matrix_t<T, 2, 2>::operator-(const matrix_t<T, 2, 2>& rhs) const noexcept -> matrix_t<T, 2, 2> {
  auto res = matrix_t<T, 2, 2>();
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      res[i][j] = this->_value[i][j] - rhs[i][j];
    }
  }
  return res;
}

template <typename T>
constexpr auto matrix_t<T, 2, 2>::operator*=(const matrix_t<T, 2, 2>& rhs) noexcept -> matrix_t<T, 2, 2>& {
  matrix_t<T, 2, 2> res;
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      T sum{};
      for (std::size_t k{}; k < rows; ++k) {
        sum += this->_value[i][k] * rhs[k][j];
      }
      res[i][j] = sum;
    }
  }
  this->_value.swap(res._value);
  return *this;
}
template <typename T>
constexpr auto matrix_t<T, 2, 2>::operator+=(const matrix_t<T, 2, 2>& rhs) noexcept -> matrix_t<T, 2, 2>& {
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      this->_value[i][j] += rhs[i][j];
    }
  }
  return *this;
}
template <typename T>
constexpr auto matrix_t<T, 2, 2>::operator-=(const matrix_t<T, 2, 2>& rhs) noexcept -> matrix_t<T, 2, 2>& {
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      this->_value[i][j] -= rhs[i][j];
    }
  }
  return *this;
}

template <typename T>
constexpr auto matrix_t<T, 2, 2>::operator[](std::size_t i) noexcept -> T* {
  assert(i < rows);
  return this->_value[i].data();
}
template <typename T>
constexpr auto matrix_t<T, 2, 2>::operator[](std::size_t i) const noexcept -> const T* {
  assert(i < rows);
  return this->_value[i].data();
}

} // namespace math
