#include "matrix_transform.hpp"
#include "common.hpp"

namespace math {

inline auto scale(const matrix4& mat, const vector3& vec) noexcept -> matrix4 {
  auto S = matrix4(1);
  S[0][0] = vec.x;
  S[1][1] = vec.y;
  S[2][2] = vec.z;
  return S * mat;
}
inline auto translate(const matrix4& mat, const vector3& vec) noexcept -> matrix4 {
  auto res = mat;
  res[3][0] += vec.x;
  res[3][1] += vec.y;
  res[3][2] += vec.z;
  return res;
}
inline auto rotate(const matrix4& mat, const float angle, const vector3& axis) noexcept -> matrix4 {
  auto s = sin(angle);
  auto c = cos(angle);
  
  auto xx = axis.x * axis.x;
  auto yy = axis.y * axis.y;
  auto zz = axis.z * axis.z;
  
  auto xy = axis.x * axis.y;
  auto xz = axis.x * axis.z;
  auto yz = axis.y * axis.z;

  auto sx = s * axis.x;
  auto sy = s * axis.y;
  auto sz = s * axis.z;


  matrix4 m;
  m[0][0] = (1 - c) * xx + c;
  m[0][1] = (1 - c) * xy + sz;
  m[0][2] = (1 - c) * xz - sy;

  m[1][0] = (1 - c) * xy - sz;
  m[1][1] = (1 - c) * yy + c;
  m[1][2] = (1 - c) * yz + sx;

  m[2][0] = (1 - c) * xz - sy;
  m[2][1] = (1 - c) * yz - sx;
  m[2][2] = (1 - c) * zz + c;

  m[3][3] = 1;
  return m * mat;
}

inline auto perspectiveRH_NO(float fov, float aspect, float near, float far) noexcept -> matrix4 {
  matrix4 result;
  auto rad = fov;
  auto halfTan = std::tan(rad * 0.5f);
  auto t = halfTan * aspect;

  result[0][0] = 1.0f/t;
  result[1][1] = 1.0f/halfTan;
  result[2][2] = - (far + near) / (far - near);
  result[2][3] = - 1.0f;
  result[3][2] = - (2.0f * far * near) / (far - near);
  
  return result;
}
inline auto lookAtRH(const vector3& eye, const vector3& center, const vector3& up) noexcept -> matrix4 {
  vector3 f = normalize(center - eye);
  vector3 s = normalize(cross(f, up));
  vector3 u = cross(s, f);

  matrix4 result(1);
  result[0][0] = s.x;
  result[1][0] = s.y;
  result[2][0] = s.z; 
  result[0][1] = u.x;
  result[1][1] = u.y;
  result[2][1] = u.z;
  result[0][2] = -f.x;
  result[1][2] = -f.y;
  result[2][2] = -f.z; 
  result[3][0] = -dot(s, eye);
  result[3][1] = -dot(u, eye);
  result[3][2] = dot(f, eye);
  
  return result;
}

} // namespace math
