#include "Surface.h"

RawModel Surface::generateSurface(ModelLoader& loader)
{
	auto vertex_count_2d = VERTEX_COUNT * VERTEX_COUNT;

	auto vertices = std::vector<GLfloat>(vertex_count_2d * 3);
	auto texture_coordinates = std::vector<GLfloat>(vertex_count_2d * 2);
	auto normals = std::vector<GLfloat>(vertex_count_2d * 3);

	auto indices = std::vector<GLuint>(6*(vertex_count_2d - 2 * VERTEX_COUNT + 1)); //[6*(VERTEX_COUNT-1)*(VERTEX_COUNT-1)]

	auto current_index = GLuint{ 0 };

	for (GLfloat i = 0; i < VERTEX_COUNT; i++)
	{
		for (GLfloat j = 0; j < VERTEX_COUNT; j++)
		{
			vertices[current_index * 3] = j / (static_cast<GLfloat>(VERTEX_COUNT) - 1.f) * SIZE;
			vertices[current_index * 3 + 1] = 0.f;
			vertices[current_index * 3 + 2] = i / (static_cast<GLfloat>(VERTEX_COUNT) - 1.f) * SIZE;

			texture_coordinates[current_index * 2] = j / (static_cast<GLfloat>(VERTEX_COUNT) - 1.f);
			texture_coordinates[current_index * 2 + 1] = i / (static_cast<GLfloat>(VERTEX_COUNT) - 1.f);

			normals[current_index * 3] = 0.f;
			normals[current_index * 3 + 1] = 1.f;
			normals[current_index * 3 + 2] = 0.f;

			current_index++;
		}
	}

	current_index = 0;

	for (auto grid_z = 0; grid_z < VERTEX_COUNT - 1; grid_z++)
	{
		for (auto grid_x = 0; grid_x < VERTEX_COUNT - 1; grid_x++)
		{
			auto top_left = GLuint{ grid_z * VERTEX_COUNT + grid_x };
			auto top_right = GLuint{ top_left + 1 };
			auto bottom_left = GLuint{ (grid_z + 1) * VERTEX_COUNT + grid_x };
			auto bottom_right = GLuint{ bottom_left + 1 };

			indices[current_index++] = top_left;
			indices[current_index++] = bottom_left;
			indices[current_index++] = top_right;
			indices[current_index++] = top_right;
			indices[current_index++] = bottom_left;
			indices[current_index++] = bottom_right;

		}
	}

	return loader.loadToVAO(vertices, texture_coordinates, normals, indices);
}

Surface::Surface(GLfloat grid_x, GLfloat grid_y, ModelLoader& loader, const ModelTexture& texture) :
	model_texture(texture),
	area_rectangle(grid_x * SIZE, grid_y * SIZE),
	raw_model(generateSurface(loader))
{
}

Surface::~Surface()
{
}
