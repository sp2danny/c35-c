
#include "pch.hpp"

#include "Common.h"

int C35::RNG::Get(int n)
{
	std::uniform_int_distribution dist(0, n-1);

	return dist( engine );
}

C35::StrVec C35::split(const std::string& s, char delim)
{
	C35::StrVec       result;
	std::stringstream ss{s};
	std::string       item;

	while (std::getline(ss, item, delim))
		result.push_back(item);

	return result;
}
