#version 330 core

struct Material {
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  float shine;
};

struct LightPoint {
  vec3 position;
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  float constant;
  float linear;
  float quadratic;
};

uniform Material u_material;
uniform LightPoint u_lightPoint;
uniform vec3 u_viewPos;

in VS_OUT {
  vec3 fragPos;
  vec3 normal;
  vec2 uv;
} fs_in;


void main() {
  
  vec3 norm = normalize(fs_in.normal);
  vec3 lightDir = normalize(u_lightPoint.position - fs_in.fragPos);
  vec3 viewDir = normalize(u_viewPos - fs_in.fragPos);
  vec3 reflectDir = reflect(-lightDir, norm);
  float distance_from_light = length(u_lightPoint.position - fs_in.fragPos);

  vec3 ambient = u_lightPoint.ambient * u_material.ambient;

  float diff = max(dot(lightDir, norm), 0.0);
  vec3 diffuse = u_lightPoint.diffuse * u_material.diffuse * diff;

  float spec = pow(max(dot(viewDir, reflectDir), 0.0), u_material.shine);
  vec3 specular = u_lightPoint.specular * u_material.specular * spec;


  float attenuation = 1.0 / (u_lightPoint.constant + u_lightPoint.linear * distance_from_light + u_lightPoint.quadratic * pow(distance_from_light, 2));

  vec3 result = attenuation * (ambient + diffuse + specular);
  gl_FragColor = vec4(result, 1.0);
}
