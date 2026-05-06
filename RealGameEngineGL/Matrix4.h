#ifndef MATRIX_4F_H

#define MATRIX_4F_H

#include "Vector3.h"

struct Matrix4f
{
private:

	float matrix4[4][4]{};

protected:

public:

	Matrix4f();

	Matrix4f(const Matrix4f& matrix4) = default;
	Matrix4f(Matrix4f&& matrix4) = default;
	Matrix4f& operator=(const Matrix4f& matrix4) = default;
	Matrix4f& operator=(Matrix4f&& matrix4) = default;

	friend bool operator==(const Matrix4f& l, const Matrix4f& r);

	void operator*=(const Matrix4f& other); //not const (there are member changes) //matrix multiplication

	void setIdentity();
	void setTranslation(const Vector3f& translation_vector3, bool set_identity);
	void setScale(const Vector3f& scale_vector3, bool set_identity);
	void setOrthogonalProjection(float w, float h, float near_plane, float far_plane, bool set_identity);

	void setRotationX(float x, bool set_identity);
	void setRotationY(float y, bool set_identity);
	void setRotationZ(float z, bool set_identity);

	~Matrix4f();

	float* getDataPointer();
	void setTransformationMatrix(const Vector3f& translation, const Vector3f& rotation, const Vector3f& scale);
	void setProjectionMatrix(float aspect_ratio, float fov, float near_plane, float far_plane);
	void setViewMatrix(const Vector3f& translation, const Vector3f& rotation);

};

#endif // !MATRIX_4_H

#include"Matrix4.hpp"

