#include "Vector2.h"
#include "Math.h"

#include<cmath>

Vector2f::Vector2f(float x = 0.f, float y = 0.f) :
	x(x), y(y)
{

}

float Vector2f::magnitude()
{
	return sqrtf(x * x + y * y);
}

Vector2f Vector2f::normalized()
{
	auto magnitude = this->magnitude();

	if (magnitude == 0.f) return Vector2f();

	return Vector2f(x / magnitude, y / magnitude);
}

Vector2f Vector2f::operator+(const Vector2f& other) const
{
	return Vector2f(x + other.x, y + other.y);
}

Vector2f Vector2f::operator-(const Vector2f& other) const
{
	return Vector2f(x - other.x, y - other.y);
}

void Vector2f::operator+=(const Vector2f& other)
{
	this->x += other.x;
	this->y += other.y;
}

void Vector2f::operator-=(const Vector2f& other)
{
	this->x -= other.x;
	this->y -= other.y;
}

Vector2f Vector2f::operator-() const
{
	return Vector2f(-x, -y);
}


Vector2f Vector2f::operator*(float other) const
{
	return Vector2f(x * other, y * other);
}


Vector2f::~Vector2f()
{
}

float Vector2f::dotProduct(const Vector2f& v1, const Vector2f& v2)
{
	return v1.x * v2.x + v1.y * v2.y;
}

float Vector2f::angleBetween_cos(Vector2f& v1, Vector2f& v2)
{
	auto m1 = v1.magnitude();
	auto m2 = v2.magnitude();

	auto dotProduct = Vector2f::dotProduct(v1, v2);

	// dp = |a|.|b|.cos0

	return dotProduct / m1 / m2;
}

bool operator==(const Vector2f& l, const Vector2f& r)
{
	return l.x == r.x && l.y == r.y;
}
