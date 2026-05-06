#ifndef SURFACE_H

#define SURFACE_H

#include "GL_INCLUDES.h"

#include "Vector2.h"
#include "RawModel.h"
#include "ModelTexture.h"
#include "ModelLoader.h"

struct Surface
{
private:

	const GLfloat SIZE = 800.f;
	const GLuint VERTEX_COUNT = //128;
		64;


	RawModel generateSurface(ModelLoader& loader);

protected:

public:

	Vector2<GLfloat> area_rectangle;
	RawModel raw_model;
	ModelTexture model_texture;

	Surface(GLfloat grid_x, GLfloat grid_y, ModelLoader& loader, const ModelTexture& texture);
	~Surface();

};


#endif // !SURFACE_H
