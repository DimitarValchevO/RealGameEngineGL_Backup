#ifndef UTILITY_H

#define UTILITY_H

#include<string>
#include<fstream>
#include<optional>
#include<chrono>
#include<random>

namespace Utility
{
	std::optional<std::string> readFileIntoString(const std::string& file_name);

	using clock_type = std::chrono::steady_clock;
	using seconds_f = std::chrono::duration<float, std::chrono::seconds::period>;
	using timepoint = std::chrono::time_point<std::chrono::steady_clock>;
	timepoint getCurrentTime();
	
	int random_int(int min_in, int max_in);
	float random_float(float min_in, float max_in);
};

#endif // !UTILITY_H

#include "Utility.hpp"