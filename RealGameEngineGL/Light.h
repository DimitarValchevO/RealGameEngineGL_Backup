#ifndef LIGHT_H

#define LIGHT_H

#include "Vector3.h"

struct Light
{
	Vector3<GLfloat> position;
	Vector3<GLfloat> color;

	Light(const Vector3<GLfloat>& position = {}, const Vector3<GLfloat>& color = {});
};

#endif // !LIGHT_H

