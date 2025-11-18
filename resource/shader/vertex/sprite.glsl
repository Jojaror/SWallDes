#version 460
layout (location = 0) in vec4 vertex; // x, y, z, w

out vec2 TexCoords;

uniform mat4 model;
uniform mat4 projection;
uniform float depth_z;

void main() {

  TexCoords = vertex.xy;
  gl_Position = projection * model * vec4(vertex.xy, depth_z, 1.0);
}
