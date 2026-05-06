#ifndef MODEL_LOADER_H

#define MODEL_LOADER_H

#include "RawModel.h"
#include "Model.h"

#include <SDL_image.h>

#include<vector>
#include<string>

class ModelLoader
{
private:

	std::vector<GLuint> m_vao_vector;
	std::vector<GLuint> m_vbo_vector;

	std::vector<GLuint> m_texture_ids;

	GLuint createVAO();
	bool storeDataInAttributeList(GLuint attributeNumber, GLsizei coordinate_size, const std::vector<GLfloat>& data);
	bool unbindVAO();

	bool bindIndicesBuffer(const std::vector<GLuint>& indices);

protected:

public:

	ModelLoader();
	~ModelLoader();

	RawModel loadToVAO(const std::vector<GLfloat>& vertices, const std::vector<GLfloat>& texture_coordinates, const std::vector<GLfloat>& normals, const std::vector<GLuint>& indices);
	RawModel loadToVAO(const Model& model);

	GLuint loadTexture(const std::string& file_name);

	bool cleanup();
};

#endif // !MODEL_LOADER_H


