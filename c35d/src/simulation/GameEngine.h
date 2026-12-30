
#pragma once

#include "pch.hpp"

#include "Command.h"
#include "Combat.h"
#include "Common.h"
#include "Board.h"

namespace C35 {

struct CommandResult {
    bool accepted = false;
    std::string reason;
    std::optional<CombatResult> combat;
};

class GameEngine
{
public:
    GameEngine(Board& board) : board(board) {}

    CommandResult Execute(const GameCommand& command);

private:
    CommandResult iExecute( AttackCommand      );
    CommandResult iExecute( MoveCommand        );
    CommandResult iExecute( MoveDirectCommand  );
    CommandResult iExecute( FlexCommand        );

    template<class T> CommandResult iExecute(T) { return {false, "Not implemented", {}}; }
    RNG rng;

    [[maybe_unused]]
    Board& board;
   
};

}
