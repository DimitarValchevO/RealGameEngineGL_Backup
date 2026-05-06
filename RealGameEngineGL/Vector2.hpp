#ifndef VECTOR_2_HPP

#define VECTOR_2_HPP

#include"GL_INCLUDES.h"

template<typename T = GLfloat>
struct Vector2
{
private:

public:

	T x, y;

	Vector2(T x = 0.f, T y = 0.f) :
		x(x), y(y) {};

	Vector2(const Vector2& vector2) = default;
	Vector2(Vector2&& vector2) = default;
	Vector2& operator=(const Vector2& vector2) = default;
	Vector2& operator=(Vector2&& vector2) = default;

	T magnitude()
	{
		return sqrtf(x * x + y * y);
	}
	Vector2 normalized()
	{
		auto magnitude = this->magnitude();

		if (magnitude == 0.f) return Vector2();

		return Vector2(x / magnitude, y / magnitude);
	}

	Vector2 operator+(const Vector2& other) const
	{
		return Vector2(x + other.x, y + other.y);
	}
	Vector2 operator-(const Vector2& other) const
	{
		return Vector2(x - other.x, y - other.y);
	}

	void operator+=(const Vector2& other)
	{
		this->x += other.x;
		this->y += other.y;
		this->z += other.z;
	}

	void operator-=(const Vector2& other)
	{
		this->x -= other.x;
		this->y -= other.y;
	}

	Vector2 operator-() const
	{
		return Vector2(-x, -y);
	}

	//Vector2 operator*(const Vector2& other) const
	//{
	//	//cross multiplication

	//	//			y1z2 - z1y2
	//	//a X b =>	x1z2 - z1x2
	//	//			x1y2 - y1x2

	//	return Vector2(y * other.z - z * other.y,
	//		x * other.z - z * other.x,
	//		x * other.y - y * other.x);
	//}
	
	Vector2 operator*(T other) const
	{
		return Vector2(x * other, y * other);
	}

	friend bool operator==(const Vector2& l, const Vector2& r)
	{
		return l.x == r.x && l.y == r.y;
	}

	~Vector2() = default;

	static T dotProduct(const Vector2& v1, const Vector2& v2)
	{
		return v1.x * v2.x + v1.y * v2.y;
	}
	static T angleBetween_cos(Vector2& v1, Vector2& v2)
	{
		auto m1 = v1.magnitude();
		auto m2 = v2.magnitude();

		auto dotProduct = Vector2::dotProduct(v1, v2);

		// dp = |a|.|b|.cos0

		return dotProduct / m1 / m2;
	}

};

#endif // !VECTOR_2_HPP
