
#include <string>
#include <random>

#include "Common.h"

struct C35::RNG::RNG_Data {

	std::mt19937 engine;
};



int C35::RNG::Get(int n)
{
	std::uniform_int_distribution dist(0, n-1);

	return dist( data->engine );
}

