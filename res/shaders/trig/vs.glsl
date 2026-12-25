#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormals;
layout (location = 2) in vec2 aUVs;
layout (location = 3) in vec4 aColor;


uniform mat4 matrix;

out vec4 o_color;

void main() {
  o_color = aColor;
  gl_Position = matrix * vec4(aPos.xyz, 1.0);
}
