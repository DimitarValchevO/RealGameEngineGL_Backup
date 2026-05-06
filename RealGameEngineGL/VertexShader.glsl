#version 400 core

in vec3 position;
in vec2 texture_coordinates;
in vec3 normal;

out vec2 pass_texture_coordinates;
out vec3 surface_vector;
out vec3 surface_to_light_vector;
out vec3 surface_to_camera_vector;
out float visibility;

uniform mat4 transformation_matrix;
uniform mat4 projection_matrix;
uniform mat4 view_matrix;
uniform vec3 light_position;
uniform float scale_down;
uniform float fake_normals;

const float fog_density = 0.0077;
const float fog_gradient = 1.618;

void main(void)
{
	vec4 world_position = transformation_matrix * vec4(position, 1.0);
	vec4 relative_position_to_camera = view_matrix * world_position;
	gl_Position = projection_matrix * relative_position_to_camera;
	pass_texture_coordinates = texture_coordinates * scale_down;

	vec3 final_normal = normal;
	if(fake_normals != 0.0)
	{
		final_normal = vec3(0.0, 1.0, 0.0);
	}

	surface_vector = (transformation_matrix * vec4(final_normal, 0.0)).xyz;
	surface_to_light_vector = light_position - world_position.xyz;

	vec4 camera_position = (inverse(view_matrix) * vec4(0.0, 0.0, 0.0, 1.0));
	surface_to_camera_vector =  camera_position.xyz - world_position.xyz;

	float distance_to_camera = length(relative_position_to_camera.xyz);
	visibility = exp(-pow((distance_to_camera * fog_density), fog_gradient));
	visibility = clamp(visibility, 0.0, 1.0);
}