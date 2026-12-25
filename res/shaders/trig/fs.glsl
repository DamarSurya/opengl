#version 330 core

in vec4 o_color;
void main() {

  gl_FragColor = vec4(o_color.xyz, 1.0);
}
