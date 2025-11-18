#version 460

uniform vec3 input_color;
out vec4 color;

void main(void) {

	color = vec4(input_color, 1.0);
}
