#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormals;
layout (location = 2) in vec2 aUVs;
layout (location = 3) in vec3 aColor;


out vec3 o_color;

void main() {
  o_color = aColor;
  gl_Position = vec4(aPos.xyz, 1.0);
}
