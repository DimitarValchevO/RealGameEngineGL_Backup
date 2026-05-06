#ifndef MATRIX_4_HPP

#define MATRIX_4_HPP

#include<memory>

#include "Vector3.h"

#include "Math.h"

template<typename T = GLfloat>
struct Matrix4
{

private:

	T matrix4[4][4]{};

protected:

public:

	Matrix4()
	{
		::memset(matrix4, 0, sizeof(float) * 16); //mattrix4
	}

	Matrix4(const Matrix4<T>& matrix4) = default;
	Matrix4(Matrix4<T>&& matrix4) = default;
	Matrix4& operator=(const Matrix4<T>& matrix4) = default;
	Matrix4& operator=(Matrix4<T>&& matrix4) = default;

	friend bool operator==(const Matrix4& l, const Matrix4& r)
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

	void operator*=(const Matrix4& other) //not const (there are member changes) //matrix multiplication
	{
		//https://www.wikihow.com/Multiply-Matrices
		//https://en.wikipedia.org/wiki/Matrix_multiplication

		const auto dimension = 4;

		auto result = Matrix4{};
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

	void setIdentity()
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
	void setTranslation(const Vector3<T>& translation_vector3, bool set_identity)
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
	void setScale(const Vector3<T>& scale_vector3, bool set_identity)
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
	void setOrthogonalProjection(T w, T h, T near_plane, T far_plane, bool set_identity)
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
	//https://en.wikipedia.org/wiki/Rotation_matrix#In_three_dimensions
	void setRotationX(T x, bool set_identity)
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
	void setRotationY(T y, bool set_identity)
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
	void setRotationZ(T z, bool set_identity)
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

	~Matrix4() = default;

	T* getDataPointer()
	{
		return &matrix4[0][0];
	}

	void setTransformationMatrix(const Vector3<T>& translation, const Vector3<T>& rotation, const Vector3<T>& scale)
	{
		// >!< combination of previous methods https://gamedev.stackexchange.com/questions/16719/what-is-the-correct-order-to-multiply-scale-rotation-and-translation-matrices-f TRS/SRT
		auto temp = Matrix4<T>{};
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

	void setProjectionMatrix(T aspect_ratio, T fov, T near_plane, T far_plane)
	{
		//matrix4 specific

		//	1 0 0 0		a 0 0 0
		//	0 1 0 0	=>	0 b 0 0
		//	0 0 1 0		0 0 c d
		//  0 0 0 1		0 0 e f

		this->setIdentity();

		T near_plane_distance = far_plane - near_plane;
		T far_plane_distance = far_plane + near_plane;
		
		T x = 1.f / tanf(Math::radians<GLfloat>(fov / 2.f));
		matrix4[0][0] = x; //a
		matrix4[1][1] = x * aspect_ratio; //b
		matrix4[2][2] = -far_plane_distance / near_plane_distance; //c
		matrix4[2][3] = -1.f; //d
		matrix4[3][2] = -2.f * far_plane * near_plane / near_plane_distance; //e
		matrix4[3][3] = 0.f; //f

	}

	void setViewMatrix(const Vector3<T>& translation, const Vector3<T>& rotation)
	{
		// >!< combination of previous methods https://gamedev.stackexchange.com/questions/16719/what-is-the-correct-order-to-multiply-scale-rotation-and-translation-matrices-f TRS/SRT
		auto temp = Matrix4<T>{};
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

};

#endif // !MATRIX_4_HPP
