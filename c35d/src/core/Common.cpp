
#include "pch.hpp"

#include "Common.h"

int C35::RNG::Get(int n)
{
	std::uniform_int_distribution dist(0, n-1);

	return dist( engine );
}

