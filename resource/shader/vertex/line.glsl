#version 460
layout (location = 0) in vec4 vertex;

uniform mat4 model;
uniform mat4 projection;
uniform float depth;

out vec2 frag_pos;

void main(void) {

  vec4 world_pos = model * vec4(vertex.xy, depth, 1.0);
  gl_Position = projection * world_pos;
  frag_pos = world_pos.xy;
}
