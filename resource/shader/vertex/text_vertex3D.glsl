


#version 460
// El VBO nos dará la posición del vértice del quad (xy) y sus coordenadas de textura (zw)
layout (location = 0) in vec4 vertex; 
out vec2 TexCoords;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    // Usamos el pipeline completo de matrices 3D
    // El vértice de la letra (vertex.xy) se considera en el plano Z=0 del espacio del modelo
    gl_Position = projection * view * model * vec4(vertex.xy, 0.0, 1.0);
    TexCoords = vertex.zw;
}
