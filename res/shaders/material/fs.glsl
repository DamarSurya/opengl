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
uniform vec3 u_viewPos;

in vec3 o_fragPos;
in vec3 o_normals;

void main() {

  vec3 norm = normalize(o_normals);
  vec3 lightDir = normalize(u_light.pos - o_fragPos);
  float diff = max(dot(norm, lightDir), 0);
  vec3 diffuse = u_material.diffuse * u_light.diffuse * diff;
  
  vec3 reflectDir = reflect(-lightDir, norm);
  vec3 viewDir = normalize(u_viewPos - o_fragPos);
  float spec = pow(max(dot(reflectDir, viewDir), 0.0), u_material.shine);
  vec3 specular = u_light.specular * u_material.specular * spec;
  
  vec3 result = diffuse + specular;
  gl_FragColor = vec4(result, 1.0);
}
