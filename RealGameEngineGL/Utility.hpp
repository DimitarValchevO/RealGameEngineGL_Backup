#ifndef UTILITY_HPP

#define UTILITY_HPP

namespace Utility
{
	template<typename T, typename ...Args>
	T factory(Args&& ...args)
	{
		return T(std::forward<Args>(args)...);
	}

	template<typename T>
	T max(T a, T b)
	{
		return (a < b) ? b : a;
	}
	template<typename T>
	T min(T a, T b)
	{
		return (a < b) ? a : b;
	}

    
};

#endif // !UTILITY_HPP
