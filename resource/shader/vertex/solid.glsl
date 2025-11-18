#version 460
layout (location = 0) in vec4 vertex; // <vec2 position, vec2 texCoords>

uniform mat4 model;
uniform mat4 projection;
uniform float depth;

void main(void) {

  gl_Position = projection * model * vec4(vertex.xy, depth, 1.0);
}
