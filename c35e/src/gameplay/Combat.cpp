
#include "pch.hpp"

#include "Combat.h"

#include "DLog.h"

namespace C35 {

CombatResult CombatSystem::Resolve(int a, int d, int ah, int dh, RNG& rng)
{
	if (a <= 0) {
		Log::Message(Log::sError, "cannot attack with that unit");
	}
	if (ah <= 0) {
		Log::Message(Log::sError, "cannot attack dead unit");
	}

	CombatResult result{{}, ah, dh};

	if (d == 0 || dh == 0)
	{
		result.defenderHP = 0;
		return result;
	}


	auto& rr = result.rounds;

	while (ah > 0 && dh > 0) {
		if (rng.Get(a+d) < a) {
			--dh;
			rr.push_back(attW);
		} else {
			--ah;
			rr.push_back(defW);
		}
		//result.rounds.push_back({ah, dh});
	}

	result.attackerHP = ah;
	result.defenderHP = dh;

	return result;
}

}
