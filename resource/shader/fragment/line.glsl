#version 460
in vec2 frag_pos;
out vec4 color;

uniform vec2 start_pos;
uniform vec2 end_pos;
uniform float dash_length;
uniform float gap_length;
uniform bool is_dotted;
uniform vec3 input_color;

void main() {

  if (is_dotted) {
    vec2 line_vec = end_pos - start_pos;
    float total_length = dash_length + gap_length;
    vec2 line_dir = normalize(line_vec);
    float proj_length = dot(frag_pos - start_pos, line_dir);
    float distance_in_pattern = mod(proj_length, total_length);
    if (distance_in_pattern < dash_length) {
      color = vec4(input_color, 1.0);
    } else {
      discard;
    }
  } else {
    color = vec4(input_color, 1.0);
  }
}
