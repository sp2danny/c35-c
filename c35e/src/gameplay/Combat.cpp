
#include "pch.hpp"

#include "Combat.h"

namespace C35 {

CombatResult CombatSystem::Resolve(int a, int d, int ah, int dh, RNG& rng)
{
	if (a < 0 || d < 0 || a + d <= 0 || ah <= 0 || dh <= 0)
		throw std::invalid_argument("Invalid combat stats");

	CombatResult result{{}, ah, dh};

	while (ah > 0 && dh > 0) {
		if (rng.Get(a+d) < a)
			--dh;
		else
			--ah;
		result.rounds.push_back({ah, dh});
	}

	result.attackerHP = ah;
	result.defenderHP = dh;

	return result;
}

}
