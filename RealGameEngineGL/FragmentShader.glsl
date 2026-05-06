#version 400 core

in vec2 pass_texture_coordinates;
in vec3 surface_vector;
in vec3 surface_to_light_vector;
in vec3 surface_to_camera_vector;
in float visibility;

out vec4 out_color;

uniform sampler2D texture_sampler;
uniform vec3 light_color;

uniform float shininess;
uniform float reflectivity;
uniform float transparent;
uniform vec3 fog_color;

void main(void)
{

	vec3 surface_normal = normalize(surface_vector);
	vec3 surface_to_light_normal = normalize(surface_to_light_vector);

	float dot_product = dot(surface_normal, surface_to_light_normal);
	//float brightness = max(dot_product, 0.0);
	float brightness = max(dot_product, 0.1);
	vec3 diffuse = brightness * light_color;

	vec3 surface_to_camera_normal = normalize(surface_to_camera_vector);
	vec3 light_direction = -surface_to_light_normal;
	vec3 reflected_light_direction = reflect(light_direction, surface_normal);

	float specular_light_factor = dot(reflected_light_direction, surface_to_camera_normal);
	specular_light_factor = max(specular_light_factor, 0.0);
	specular_light_factor = pow(specular_light_factor, reflectivity);
	vec3 specular_light = specular_light_factor * shininess * light_color;

	vec4 texture_color = texture(texture_sampler, pass_texture_coordinates);
	
	
		if(texture_color.a < 0.5)
			discard;

	out_color = vec4(diffuse, 1.0) * texture_color + vec4(specular_light, 1.0);
	out_color = mix(vec4(fog_color, 1.0), out_color, visibility);

	//out_color = texture(texture_sampler, pass_texture_coordinates);
}