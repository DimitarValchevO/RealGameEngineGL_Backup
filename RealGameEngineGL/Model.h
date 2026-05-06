#ifndef MODEL_H

#define MODEL_H

#include<vector>
#include "Vector3.h"
// --TODO RENAME--
struct Model
{
	std::vector<GLfloat> vertex_array;
	std::vector<GLfloat> texture_coordinates_array;
	std::vector<GLfloat> normals_array;
	std::vector<GLuint> indices_array;
	GLfloat far_point_distance;

	Model(const std::vector<GLfloat>& vertex_array, 
		const std::vector<GLfloat>& texture_coordinates_array = {}, const std::vector<GLfloat>& normals_array = {}, const std::vector<GLuint>& indices_array = {}, GLfloat far_point_distance = 0.f);

};

#endif // !MODEL_H


