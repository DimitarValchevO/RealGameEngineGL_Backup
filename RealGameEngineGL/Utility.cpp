#include "Utility.h"

#include "Math.h"

std::optional<std::string> Utility::readFileIntoString(const std::string& file_name)
{
	auto file = std::ifstream{ file_name };
	if (!file.is_open())
		return {};

	auto content = std::string{ (std::istreambuf_iterator<char>(file)), (std::istreambuf_iterator<char>()) };

	return content;
}

Utility::timepoint Utility::getCurrentTime()
{
	return clock_type::now();
}

int Utility::random_int(int min_in, int max_in)
{
	static auto generator = std::random_device{};
	auto distribution = std::uniform_int_distribution(min_in, max_in);
	return distribution(generator);
}

float Utility::random_float(float min_in, float max_in)
{
	static auto generator = std::random_device{};
	auto distribution = std::uniform_real_distribution<float>(min_in, max_in);
	return distribution(generator);
}
