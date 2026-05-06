#include "Vector3.h"
#include "Math.h"

#include<cmath>

Vector3f::Vector3f(float x = 0.f, float y = 0.f, float z = 0.f) :
	x(x), y(y), z(z)
{

}

float Vector3f::magnitude()
{
	return sqrtf(x * x + y * y + z * z);
}

Vector3f Vector3f::normalized()
{
	auto magnitude = this->magnitude();

	if (magnitude == 0.f) return Vector3f();

	return Vector3f(x / magnitude, y / magnitude, z / magnitude);
}

Vector3f Vector3f::operator+(const Vector3f& other) const
{
	return Vector3f(x + other.x, y + other.y, z + other.z);
}

Vector3f Vector3f::operator-(const Vector3f& other) const
{
	return Vector3f(x - other.x, y - other.y, z - other.z);
}

void Vector3f::operator+=(const Vector3f& other)
{
	this->x += other.x;
	this->y += other.y;
	this->z += other.z;
}

void Vector3f::operator-=(const Vector3f& other)
{
	this->x -= other.x;
	this->y -= other.y;
	this->z -= other.z;
}

Vector3f Vector3f::operator-() const
{
	return Vector3f(-x, -y, -z);
}

Vector3f Vector3f::operator*(const Vector3f& other) const
{
	//cross multiplication

	//			y1z2 - z1y2
	//a X b =>	x1z2 - z1x2
	//			x1y2 - y1x2

	return Vector3f(y * other.z - z * other.y,
		x * other.z - z * other.x,
		x * other.y - y * other.x);
}

Vector3f Vector3f::operator*(float other) const
{
	return Vector3f(x * other, y * other, z * other);
}


Vector3f::~Vector3f()
{
}

float Vector3f::dotProduct(const Vector3f& v1, const Vector3f& v2)
{
	return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

float Vector3f::angleBetween_cos(Vector3f& v1, Vector3f& v2)
{
	auto m1 = v1.magnitude();
	auto m2 = v2.magnitude();

	auto dotProduct = Vector3f::dotProduct(v1, v2);

	// dp = |a|.|b|.cos0

	return dotProduct / m1 / m2;
}

bool operator==(const Vector3f& l, const Vector3f& r)
{
	return l.x == r.x && l.y == r.y && l.z == r.z;
}
