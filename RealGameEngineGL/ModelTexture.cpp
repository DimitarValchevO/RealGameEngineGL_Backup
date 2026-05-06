#include "ModelTexture.h"

bool operator==(const ModelTexture& l, const ModelTexture& r)
{
	return l.texture_id == r.texture_id;
}

ModelTexture::ModelTexture(GLuint texture_id, GLfloat shininess, GLfloat reflectivity, GLfloat scale_down, bool transparent, bool fake_normals) :
	texture_id(texture_id),
	shininess(shininess),
	reflectivity(reflectivity),
	scale_down(scale_down),
	transparent(transparent),
	fake_normals(fake_normals)
{
}
