#version 330 core

struct Material {
  vec3 diffuse;
  vec3 specular;
  float shine;
};
struct Light {
  vec3 pos;
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
};

uniform Material u_material;
uniform Light u_light;

in vec3 o_fragPos;
in vec3 o_normals;

void main() {

  vec3 norm = normalize(o_normals);
  vec3 lightDir = normalize(u_light.pos - o_fragPos);
  float diff = max(dot(norm, lightDir), 0);
  vec3 diffuse = u_material.diffuse * u_light.diffuse * diff;


  vec3 result = diffuse;
  gl_FragColor = vec4(result, 1.0);
}
