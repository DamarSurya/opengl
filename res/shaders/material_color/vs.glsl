#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormals;
layout (location = 2) in vec2 aUVs;

layout (std140) uniform Matrices {
  uniform mat4 projection;
  uniform mat4 view;
};
uniform mat4 u_transform;

out VS_OUT {
  vec3 fragPos;
  vec3 normal;
  vec2 uv;
} vs_out;


void main() {
  vs_out.fragPos = aPos;
  vs_out.normal = normalize(transpose(inverse(mat3(u_transform))) * aNormals);
  vs_out.uv = aUVs;
  gl_Position = projection * view * u_transform * vec4(aPos, 1.0);
}
