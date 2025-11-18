


#version 460
layout (location = 0) in vec3 aPos; // Entrada: Vértice con 3 componentes (x, y, z)

// Uniforms para las transformaciones 3D
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    // Transformación estándar para gráficos 3D
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
