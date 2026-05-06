#ifndef VECTOR_3F_H

#define VECTOR_3F_H

struct Vector3f
{
private:

public:

	float x, y, z;

	Vector3f(float x, float y, float z);

	Vector3f(const Vector3f& vector3) = default;
	Vector3f(Vector3f&& vector3) = default;
	Vector3f& operator=(const Vector3f& vector3) = default;
	Vector3f& operator=(Vector3f&& vector3) = default;

	float magnitude();
	Vector3f normalized();

	Vector3f operator+(const Vector3f& other) const;
	Vector3f operator-(const Vector3f& other) const;
	void operator+=(const Vector3f& other);
	void operator-=(const Vector3f& other);
	Vector3f operator-() const;
	Vector3f operator*(const Vector3f& other) const;
	Vector3f operator*(float other) const;

	friend bool operator==(const Vector3f& l, const Vector3f& r);

	~Vector3f();

	static float dotProduct(const Vector3f& v1, const Vector3f& v2);
	static float angleBetween_cos(Vector3f& v1, Vector3f& v2);

};

#endif // !VECTOR_3F_H

#include"Vector3.hpp"
