#include "Camera.h"

Camera::Camera(const Vector3<GLfloat>& position, const Vector3<GLfloat>& rotation) :
	position(position),
	rotation(rotation)
{
}

void Camera::move(const Vector3<GLfloat>& vector)
{
	position += vector;
}

void Camera::rotate(const Vector3<GLfloat>& vector)
{
	rotation += vector;
}
