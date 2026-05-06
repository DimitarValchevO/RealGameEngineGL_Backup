#ifndef MATH_HPP

#define MATH_HPP

namespace Math
{
	template<typename T>
	T lerp(const T& t1, const T& t2, float t)
	{
		return t1 * (1.f - t) + t2 * t;
	}

	template<typename T>
	T radians(T degrees)
	{
		return std::numbers::pi_v < T> / 180.f * degrees;
	}
	
	template<typename T>
	T degrees(T radians)
	{
		return 180.f / std::numbers::pi_v<T> * radians;
	}
}
#endif // !MATH_HPP
