#ifndef CAMERA_H

#define CAMERA_H

#include "Vector3.h"

struct Camera
{
	Vector3<GLfloat> position;
	Vector3<GLfloat> rotation;

	Camera(const Vector3<GLfloat>& position = {}, const Vector3<GLfloat>& rotation = {});

	void move(const Vector3<GLfloat>& vector);
	void rotate(const Vector3<GLfloat>& vector);
};

#endif // !CAMERA_H

