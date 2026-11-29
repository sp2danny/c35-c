
#pragma once

#include <variant>

#include "Common.h"
#include "Repository.h"
#include "Unit.h"
#include "Player.h"

namespace C35
{

struct MoveCommand {
	Ref<Unit> unit;
	Pos destination;
};

struct AttackCommand {
	Ref<Unit> attacker;
	//Ref<Unit> defender;
	Dir6 dir;
};

struct FortifyCommand {
	Ref<Unit> unit;
};

struct RoadCommand {
	Ref<Unit> unit;
};

struct EndTurnCommand {
	Ref<Player> player;
};

struct GameCommand
{
	template<typename T>
	GameCommand(const T& cmd)
		: command{cmd}
	{}

	void Execute();

	std::variant<
		MoveCommand,
		AttackCommand,
		FortifyCommand,
		RoadCommand,
		EndTurnCommand
	> command;
};


}

