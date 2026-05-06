#include "Model.h"

Model::Model(const std::vector<GLfloat>& vertex_array, const std::vector<GLfloat>& texture_coordinates_array, const std::vector<GLfloat>& normals_array, const std::vector<GLuint>& indices_array, GLfloat far_point_distance) :
	vertex_array(vertex_array),
	texture_coordinates_array(texture_coordinates_array),
	normals_array(normals_array),
	indices_array(indices_array),
	far_point_distance(far_point_distance)
{
}
