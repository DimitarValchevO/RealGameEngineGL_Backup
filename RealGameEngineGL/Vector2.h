#ifndef VECTOR_2F_H

#define VECTOR_2F_H

struct Vector2f
{
private:

public:

	float x, y;

	Vector2f(float x, float y);

	Vector2f(const Vector2f& vector2) = default;
	Vector2f(Vector2f&& vector2) = default;
	Vector2f& operator=(const Vector2f& vector2) = default;
	Vector2f& operator=(Vector2f&& vector2) = default;

	float magnitude();
	Vector2f normalized();

	Vector2f operator+(const Vector2f& other) const;
	Vector2f operator-(const Vector2f& other) const;
	void operator+=(const Vector2f& other);
	void operator-=(const Vector2f& other);
	Vector2f operator-() const;
	//Vector2f operator*(const Vector2f& other) const;
	Vector2f operator*(float other) const;

	friend bool operator==(const Vector2f& l, const Vector2f& r);

	~Vector2f();

	static float dotProduct(const Vector2f& v1, const Vector2f& v2);
	static float angleBetween_cos(Vector2f& v1, Vector2f& v2);

};

#endif // !VECTOR_2F_H

#include"Vector2.hpp"
