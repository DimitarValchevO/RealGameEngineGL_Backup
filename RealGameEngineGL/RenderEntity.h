#ifndef RENDER_ENTITY_H

#define RENDER_ENTITY_H

#include"TexturedModel.h"
#include"Vector3.h"

struct RenderEntity
{
	TexturedModel& textured_model;
	Vector3<GLfloat> position;
	Vector3<GLfloat> rotation;
	Vector3<GLfloat> scale;

	RenderEntity(TexturedModel& textured_model, const Vector3<GLfloat>& position = {}, const Vector3<GLfloat>& rotation = {}, const Vector3<GLfloat>& scale = { 1.f, 1.f, 1.f });

	void translate(const Vector3<GLfloat>& vector);
	void rotate(const Vector3<GLfloat>& vector);
	void changeScale(const Vector3<GLfloat>& vector);
};

#endif // !RENDER_ENTITY_H


