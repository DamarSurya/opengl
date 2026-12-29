#pragma once
#include "matrix_template.hpp"
#include "quaternion_template.hpp"
#include "vector_template.hpp"
namespace math {
using matrix4 = matrix_t<float, 4, 4>;
using dmatrix4 = matrix_t<double, 4, 4>;
using imatrix4 = matrix_t<int, 4, 4>;
using uimatrix4 = matrix_t<unsigned int, 4, 4>;

using matrix3 = matrix_t<float, 3, 3>;
using dmatrix3 = matrix_t<double, 3, 3>;
using imatrix3 = matrix_t<int, 3, 3>;
using uimatrix3 = matrix_t<unsigned int, 3, 3>;

using matrix2 = matrix_t<float, 2, 2>;
using dmatrix2 = matrix_t<double, 2, 2>;
using imatrix2 = matrix_t<int, 2, 2>;
using uimatrix2 = matrix_t<unsigned int, 2, 2>;

using vector4 = vector_t<float, 4>;
using dvector4 = vector_t<double, 4>;
using ivector4 = vector_t<int, 4>;
using uivector4 = vector_t<unsigned int, 4>;

using vector3 = vector_t<float, 3>;
using dvector3 = vector_t<double, 3>;
using ivector3 = vector_t<int, 3>;
using uivector3 = vector_t<unsigned int, 3>;

using vector2 = vector_t<float, 2>;
using dvector2 = vector_t<double, 2>;
using ivector2 = vector_t<int, 2>;
using uivector2 = vector_t<unsigned int, 2>;

using quaternion = quaternion_t<float>;
using dquaternion = quaternion_t<double>;

} // namespace math
