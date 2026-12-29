#include "value_ptr.hpp"

namespace math {
template <typename T, std::size_t Tsize>
inline auto get_ptr(const vector_t<T, Tsize>& vec) noexcept -> const T* {
  return static_cast<const T*>(&vec[0]);
}
template <typename T, std::size_t Trows, std::size_t Tcols>
inline auto get_ptr(const matrix_t<T, Trows, Tcols>& mat) noexcept -> const T* {
  return static_cast<const T*>(&mat[0][0]);
}
template <typename T>
inline auto get_ptr(const quaternion_t<T>& quat) noexcept -> const T* {
  return static_cast<const T*>(&quat[0]);
}
} // namespace math
