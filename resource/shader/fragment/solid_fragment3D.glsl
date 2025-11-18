


#version 460
out vec4 FragColor;

uniform vec4 input_color; // <-- Cambiado de vec3 a vec4

void main() {
    FragColor = input_color; // <-- Se asigna directamente el color con su alfa
}