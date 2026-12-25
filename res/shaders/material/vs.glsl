#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormals;
layout (location = 2) in vec3 aUVs;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 transform;


out vec3 o_fragPos;
out vec3 o_normals;

void main() {
  mat4 mvp = projection * view * transform;
  o_fragPos = aPos;
  o_normals = normalize(transpose(inverse(mat3(transform))) * aNormals);
  gl_Position = mvp * vec4(aPos, 1.0);   
}

