#version 460
out vec4 FragColor;

in vec4 v_world_pos; // Recibimos la posición en el mundo desde el vertex shader

uniform vec4 input_color;

// Nuevos uniformes para la línea punteada
uniform bool u_is_dotted;
uniform vec3 u_start_pos;
uniform float u_dash_length;
uniform float u_gap_length;

void main() {
    if (!u_is_dotted) {
        // Si no es punteada, simplemente la dibujamos
        FragColor = input_color;
        return;
    }

    // Lógica para el punteado
    float total_pattern_length = u_dash_length + u_gap_length;
    // Calculamos la distancia de este fragmento desde el inicio de la línea
    float distance_from_start = distance(v_world_pos.xyz, u_start_pos);
    
    // Usamos 'mod' para ver en qué parte del patrón (guion + espacio) estamos
    float location_in_pattern = mod(distance_from_start, total_pattern_length);

    if (location_in_pattern < u_dash_length) {
        // Si estamos en la parte del guion, pintamos el fragmento
        FragColor = input_color;
    } else {
        // Si estamos en la parte del espacio, lo descartamos (lo hacemos invisible)
        discard;
    }
}
