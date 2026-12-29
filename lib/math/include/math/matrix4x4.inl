#include "matrix4x4.hpp"

namespace math {
template <typename T>
template <typename U>
constexpr matrix_t<T, 4, 4>::matrix_t(U v) noexcept {
  for (std::size_t i{}; i < std::min(rows, columns); ++i) {
    this->_value[i][i] = static_cast<T>(v);
  }
}
template <typename T>
template <typename X0, typename Y0, typename Z0, typename W0,
          typename X1, typename Y1, typename Z1, typename W1,
          typename X2, typename Y2, typename Z2, typename W2,
          typename X3, typename Y3, typename Z3, typename W3>
constexpr matrix_t<T, 4, 4>::matrix_t(X0 x0, Y0 y0, Z0 z0, W0 w0,
                                      X1 x1, Y1 y1, Z1 z1, W1 w1,
                                      X2 x2, Y2 y2, Z2 z2, W2 w2,
                                      X3 x3, Y3 y3, Z3 z3, W3 w3) noexcept {
  static_assert(std::is_arithmetic_v<X0> && std::is_arithmetic_v<Y0> && std::is_arithmetic_v<Z0> && std::is_arithmetic_v<W0>);
  static_assert(std::is_arithmetic_v<X1> && std::is_arithmetic_v<Y1> && std::is_arithmetic_v<Z1> && std::is_arithmetic_v<W1>);
  static_assert(std::is_arithmetic_v<X2> && std::is_arithmetic_v<Y2> && std::is_arithmetic_v<Z2> && std::is_arithmetic_v<W2>);
  static_assert(std::is_arithmetic_v<X3> && std::is_arithmetic_v<Y3> && std::is_arithmetic_v<Z3> && std::is_arithmetic_v<W3>);

  this->_value[0][0] = static_cast<T>(x0);
  this->_value[0][1] = static_cast<T>(y0);
  this->_value[0][2] = static_cast<T>(z0);
  this->_value[0][3] = static_cast<T>(w0);

  this->_value[1][0] = static_cast<T>(x1);
  this->_value[1][1] = static_cast<T>(y1);
  this->_value[1][2] = static_cast<T>(z1);
  this->_value[1][3] = static_cast<T>(w1);

  this->_value[2][0] = static_cast<T>(x2);
  this->_value[2][1] = static_cast<T>(y2);
  this->_value[2][2] = static_cast<T>(z2);
  this->_value[2][3] = static_cast<T>(w2);

  this->_value[3][0] = static_cast<T>(x3);
  this->_value[3][1] = static_cast<T>(y3);
  this->_value[3][2] = static_cast<T>(z3);
  this->_value[3][3] = static_cast<T>(w3);



}

template <typename T>
constexpr auto matrix_t<T, 4, 4>::swap(matrix_t<T, 4, 4>& rhs) noexcept -> void {
  this->_value.swap(rhs._value);
}

template <typename T>
template <typename U>
constexpr auto matrix_t<T, 4, 4>::operator*(const U scalar) const noexcept -> matrix_t<T, 4, 4> {
  auto res = matrix_t<T, 4, 4>();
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
constexpr auto matrix_t<T, 4, 4>::operator/(const U scalar) const noexcept -> matrix_t<T, 4, 4> {
  auto res = matrix_t<T, 4, 4>();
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
constexpr auto matrix_t<T, 4, 4>::operator*=(const U scalar) noexcept -> matrix_t<T, 4, 4>& {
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
constexpr auto matrix_t<T, 4, 4>::operator/=(const U scalar) noexcept -> matrix_t<T, 4, 4>& {
  T v = static_cast<T>(scalar);
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      this->_value[i][j] /= v;
    }
  }
  return *this;
}

template <typename T>
constexpr auto matrix_t<T, 4, 4>::operator*(const matrix_t<T, 4, 4>& rhs) const noexcept -> matrix_t<T, 4, 4> {
  auto res = matrix_t<T, 4, 4>();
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
constexpr auto matrix_t<T, 4, 4>::operator+(const matrix_t<T, 4, 4>& rhs) const noexcept -> matrix_t<T, 4, 4> {
  auto res = matrix_t<T, 4, 4>();
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      res[i][j] = this->_value[i][j] + rhs[i][j];
    }
  }
  return res;
}
template <typename T>
constexpr auto matrix_t<T, 4, 4>::operator-(const matrix_t<T, 4, 4>& rhs) const noexcept -> matrix_t<T, 4, 4> {
  auto res = matrix_t<T, 4, 4>();
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      res[i][j] = this->_value[i][j] - rhs[i][j];
    }
  }
  return res;
}

template <typename T>
constexpr auto matrix_t<T, 4, 4>::operator*=(const matrix_t<T, 4, 4>& rhs) noexcept -> matrix_t<T, 4, 4>& {
  matrix_t<T, 4, 4> res;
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
constexpr auto matrix_t<T, 4, 4>::operator+=(const matrix_t<T, 4, 4>& rhs) noexcept -> matrix_t<T, 4, 4>& {
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      this->_value[i][j] += rhs[i][j];
    }
  }
  return *this;
}
template <typename T>
constexpr auto matrix_t<T, 4, 4>::operator-=(const matrix_t<T, 4, 4>& rhs) noexcept -> matrix_t<T, 4, 4>& {
  for (std::size_t i{}; i < rows; ++i) {
    for (std::size_t j{}; j < columns; ++j) {
      this->_value[i][j] -= rhs[i][j];
    }
  }
  return *this;
}

template <typename T>
constexpr auto matrix_t<T, 4, 4>::operator[](std::size_t i) noexcept -> T* {
  assert(i < rows);
  return this->_value[i].data();
}
template <typename T>
constexpr auto matrix_t<T, 4, 4>::operator[](std::size_t i) const noexcept -> const T* {
  assert(i < rows);
  return this->_value[i].data();
}

} // namespace math
