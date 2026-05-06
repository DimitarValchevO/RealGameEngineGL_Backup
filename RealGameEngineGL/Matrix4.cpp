#include "Matrix4.h"

#include<memory>

Matrix4f::Matrix4f()
{
	::memset(matrix4, 0, sizeof(float) * 16); //matrix4
}

void Matrix4f::operator*=(const Matrix4f& other)
{
	//https://www.wikihow.com/Multiply-Matrices
	//https://en.wikipedia.org/wiki/Matrix_multiplication

	const auto dimension = 4;

	auto result = Matrix4f{};
	for (auto i = 0; i < dimension; i++)
	{
		for (auto j = 0; j < dimension; j++)
		{
			result.matrix4[i][j] =
				matrix4[i][0] * other.matrix4[0][j] +
				matrix4[i][1] * other.matrix4[1][j] +
				matrix4[i][2] * other.matrix4[2][j] +
				matrix4[i][3] * other.matrix4[3][j];
		}
	}

	::memcpy(matrix4, result.matrix4, sizeof(float) * 16);
}

void Matrix4f::setIdentity()
{
	::memset(matrix4, 0, sizeof(float) * 16);

	const auto dimension = 4; //matrix4

	//	0 0 0 0		1 0 0 0
	//	0 0 0 0	=>	0 1 0 0
	//	0 0 0 0		0 0 1 0
	//  0 0 0 0		0 0 0 1

	for (auto i = 0; i < dimension; i++)
		matrix4[i][i] = 1.f;
}

void Matrix4f::setTranslation(const Vector3f& translation_vector3, bool set_identity)
{
	//matrix4 specific

	//	1 0 0 0		1 0 0 0
	//	0 1 0 0	=>	0 1 0 0
	//	0 0 1 0		0 0 1 0
	//  0 0 0 1		x y z 1

	if(set_identity) this->setIdentity();

	matrix4[3][0] = translation_vector3.x;
	matrix4[3][1] = translation_vector3.y;
	matrix4[3][2] = translation_vector3.z;

}

void Matrix4f::setScale(const Vector3f& scale_vector3, bool set_identity)
{
	//matrix4 specific

	//	1 0 0 0		x 0 0 0
	//	0 1 0 0	=>	0 y 0 0
	//	0 0 1 0		0 0 z 0
	//  0 0 0 1		0 0 0 1

	if (set_identity) this->setIdentity();

	matrix4[0][0] = scale_vector3.x;
	matrix4[1][1] = scale_vector3.y;
	matrix4[2][2] = scale_vector3.z;
}

void Matrix4f::setOrthogonalProjection(float w, float h, float near_plane, float far_plane, bool set_identity)
{
	//matrix4 specific

	//	1 0 0 0		a 0 0 0
	//	0 1 0 0	=>	0 b 0 0
	//	0 0 1 0		0 0 c 0
	//  0 0 0 1		0 0 0 d

	if (set_identity) this->setIdentity();

	matrix4[0][0] = 2.f / w; //a
	matrix4[1][1] = 2.f / h; //b
	matrix4[2][2] = 1.f / (far_plane - near_plane); //c
	matrix4[3][2] = -(near_plane / (far_plane - near_plane)); //d

}

void Matrix4f::setRotationX(float x, bool set_identity)
{
	//	1		0		0
	//	0		cosx	-sinx
	//	0		sinx	cosx

	if (set_identity) this->setIdentity();

	matrix4[1][1] = cosf(x);
	matrix4[1][2] = -sinf(x);
	matrix4[2][1] = sinf(x);
	matrix4[2][2] = cosf(x);
}

void Matrix4f::setRotationY(float y, bool set_identity)
{
	//	cosy	0		siny
	//	0		1		0
	//	-siny	0		cosy

	if (set_identity) this->setIdentity();

	matrix4[0][0] = cosf(y);
	matrix4[0][2] = sinf(y);
	matrix4[2][0] = -sinf(y);
	matrix4[2][2] = cosf(y);
}

void Matrix4f::setRotationZ(float z, bool set_identity)
{
	//	cosz	-sinz	0
	//	sinz	cosz	0
	//	0		0		1

	if (set_identity) this->setIdentity();

	matrix4[0][0] = cosf(z);
	matrix4[0][1] = -sinf(z);
	matrix4[1][0] = sinf(z);
	matrix4[1][1] = cosf(z);
}
// !TODO!
Matrix4f::~Matrix4f()
{
}

float* Matrix4f::getDataPointer()
{
	return &matrix4[0][0];
}

void Matrix4f::setTransformationMatrix(const Vector3f& translation, const Vector3f& rotation, const Vector3f& scale)
{
	// >!< combination of previous methods https://gamedev.stackexchange.com/questions/16719/what-is-the-correct-order-to-multiply-scale-rotation-and-translation-matrices-f TRS/SRT
	auto temp = Matrix4f{};
	this->setIdentity();

	temp.setScale(scale, true);
	*this *= temp;

	temp.setRotationX(rotation.x, true);
	*this *= temp;

	temp.setRotationY(rotation.y, true);
	*this *= temp;

	temp.setRotationZ(rotation.z, true);
	*this *= temp;

	temp.setTranslation(translation, true);
	*this *= temp;

}

void Matrix4f::setProjectionMatrix(float aspect_ratio, float fov, float near_plane, float far_plane)
{
	//matrix4 specific

	//	1 0 0 0		a 0 0 0
	//	0 1 0 0	=>	0 b 0 0
	//	0 0 1 0		0 0 c d
	//  0 0 0 1		0 0 e f

	this->setIdentity();

	float near_plane_distance = far_plane - near_plane;
	float far_plane_distance = far_plane + near_plane;

	float x = 1.f / tanf(Math::radians<GLfloat>(fov / 2.f));
	matrix4[0][0] = x; //a
	matrix4[1][1] = x * aspect_ratio; //b
	matrix4[2][2] = -far_plane_distance / near_plane_distance; //c
	matrix4[2][3] = -1.f; //d
	matrix4[3][2] = -2.f * far_plane * near_plane / near_plane_distance; //e
	matrix4[3][3] = 0.f; //f

}

void Matrix4f::setViewMatrix(const Vector3f& translation, const Vector3f& rotation)
{
	// >!< combination of previous methods https://gamedev.stackexchange.com/questions/16719/what-is-the-correct-order-to-multiply-scale-rotation-and-translation-matrices-f TRS/SRT
	auto temp = Matrix4f{};
	this->setIdentity();

	temp.setTranslation(-translation, true);
	*this *= temp;

	temp.setRotationX(rotation.x, true);
	*this *= temp;

	temp.setRotationY(rotation.y, true);
	*this *= temp;

	temp.setRotationZ(rotation.z, true);
	*this *= temp;

	//temp.setScale(scale, true);
	//*this *= temp;

	//TODO_0_
	//as of now doing the opposite
}
//TODO

bool operator==(const Matrix4f& l, const Matrix4f& r)
{
	const auto dimension = 4;

	for (auto i = 0; i < dimension; i++)
	{
		for (auto j = 0; j < dimension; j++)
		{
			if (l.matrix4[i][j] != r.matrix4[i][j])return false;
		}
	}
	return true;
}