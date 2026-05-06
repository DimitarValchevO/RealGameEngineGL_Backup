#ifndef VECTOR_3_HPP

#define VECTOR_3_HPP

#include"GL_INCLUDES.h"

template<typename T = GLfloat>
struct Vector3
{
private:

public:

	T x, y, z;

	Vector3(T x = 0.f, T y = 0.f, T z = 0.f) :
		x(x), y(y), z(z) {};

	Vector3(const Vector3& vector3) = default;
	Vector3(Vector3&& vector3) = default;
	Vector3& operator=(const Vector3& vector3) = default;
	Vector3& operator=(Vector3&& vector3) = default;

	T magnitude()
	{
		return sqrtf(x * x + y * y + z * z);
	}
	Vector3 normalized()
	{
		auto magnitude = this->magnitude();

		if (magnitude == 0.f) return Vector3();

		return Vector3(x / magnitude, y / magnitude, z / magnitude);
	}

	Vector3 operator+(const Vector3& other) const
	{
		return Vector3(x + other.x, y + other.y, z + other.z);
	}
	Vector3 operator-(const Vector3& other) const
	{
		return Vector3(x - other.x, y - other.y, z - other.z);
	}

	void operator+=(const Vector3& other)
	{
		this->x += other.x;
		this->y += other.y;
		this->z += other.z;
	}

	void operator-=(const Vector3& other)
	{
		this->x -= other.x;
		this->y -= other.y;
		this->z -= other.z;
	}

	Vector3 operator-() const
	{
		return Vector3(-x, -y, -z);
	}

	Vector3 operator*(const Vector3& other) const
	{
		//cross multiplication

		//			y1z2 - z1y2
		//a X b =>	x1z2 - z1x2
		//			x1y2 - y1x2

		return Vector3(y * other.z - z * other.y,
			x * other.z - z * other.x,
			x * other.y - y * other.x);
	}
	Vector3 operator*(T other) const
	{
		return Vector3(x * other, y * other, z * other);
	}

	friend bool operator==(const Vector3& l, const Vector3& r)
	{
		return l.x == r.x && l.y == r.y && l.z == r.z;
	}

	~Vector3() = default;

	static T dotProduct(const Vector3& v1, const Vector3& v2)
	{
		return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
	}
	static T angleBetween_cos(Vector3& v1, Vector3& v2)
	{
		auto m1 = v1.magnitude();
		auto m2 = v2.magnitude();

		auto dotProduct = Vector3::dotProduct(v1, v2);

		// dp = |a|.|b|.cos0

		return dotProduct / m1 / m2;
	}

};

#endif // !VECTOR_3_HPP
