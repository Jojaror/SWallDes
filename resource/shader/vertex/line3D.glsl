#version 460
layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

// Variable de salida para la posición en el mundo
out vec4 v_world_pos;

void main() {
    // Calculamos la posición en el mundo y la pasamos al fragment shader
    v_world_pos = model * vec4(aPos, 1.0);
    gl_Position = projection * view * v_world_pos;
}
