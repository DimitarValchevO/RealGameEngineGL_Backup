#ifndef MODEL_TEXTURE_H

#define MODEL_TEXTURE_H

#include "GL_INCLUDES.h"

#include<SDL_image.h>

#include<functional>

struct ModelTexture
{
	GLuint texture_id;

	GLfloat shininess = 0.f;
	GLfloat reflectivity = 1.f;
	GLfloat scale_down = 1.f;
	bool transparent = false;
	bool fake_normals = false;

	ModelTexture(GLuint texture_id, GLfloat shininess = 0.f, GLfloat reflectivity = 1.f, GLfloat scale_down = 1.f, bool transparent = false, bool fake_normals = false);

	friend bool operator==(const ModelTexture& l, const ModelTexture& r);
};

template<> struct std::hash<ModelTexture>
{
	std::size_t operator()(const ModelTexture& model_texture) const noexcept
	{
		return std::hash<GLuint>{}(model_texture.texture_id);
	}
};

#endif // !MODEL_TEXTURE_H

