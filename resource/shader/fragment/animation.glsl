#version 460
in vec2 TexCoords;
out vec4 color;

uniform sampler2D image;
uniform vec3 sprite_color;
uniform float uv_x;
uniform float uv_y;
uniform float nx_frames;
uniform float ny_frames;

float x;
float y;

void main() {

  x = 1.0 / nx_frames;
  y = 1.0 / ny_frames;
  color = vec4(sprite_color, 1.0) * texture(image, vec2(TexCoords.x * x, TexCoords.y * y) + vec2(x * uv_x, y * uv_y));
}
