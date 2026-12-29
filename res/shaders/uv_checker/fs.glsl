#version 330 core

in vec2 vUv; // Koordinat UV (0.0 - 1.0)
out vec4 fragColor;

void main() {
    float scale = 8.0;

    // Bagi ruang UV menjadi grid kotak
    vec2 grid = floor(vUv * scale);

    // Hitung paritas kotak (ganjil/genap)
    float checker = mod(grid.x + grid.y, 2.0);

    vec3 purple = vec3(0.62, 0.0, 0.85); // Ungu terang
    vec3 white  = vec3(0.0);

    vec3 color = mix(white, purple, checker);
    fragColor = vec4(color, 1.0);
}
