
#pragma once

#include "pch.hpp"

#include "Common.h"

namespace C35 {

enum CombatRound { attW, defW };

struct CombatResult {
    std::vector<CombatRound> rounds;
    int attackerHP, defenderHP;
};

class CombatSystem {
public:
    static CombatResult Resolve(int attack, int defense, int attackerHP,
                                int defenderHP, RNG& rng);
};

}
