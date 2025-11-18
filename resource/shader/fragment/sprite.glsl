#version 460
in vec2 TexCoords;
out vec4 color;

uniform sampler2D image;
uniform vec3 sprite_color;

void main() {
   
  color = vec4(sprite_color, 1.0) * texture(image, TexCoords);
}
