#include "RenderEntity.h"

RenderEntity::RenderEntity(TexturedModel& textured_model, const Vector3<GLfloat>& position, const Vector3<GLfloat>& rotation, const Vector3<GLfloat>& scale) :
	textured_model(textured_model),
	position(position),
	scale(scale)
{
}

void RenderEntity::translate(const Vector3<GLfloat>& vector)
{
	this->position += vector;
}

void RenderEntity::rotate(const Vector3<GLfloat>& vector)
{
	this->rotation += vector;
}

void RenderEntity::changeScale(const Vector3<GLfloat>& vector)
{
	this->scale += vector;
}
