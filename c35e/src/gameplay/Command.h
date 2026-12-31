
#pragma once

#include "pch.hpp"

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

struct MoveDirectCommand {
	Ref<Unit> unit;
	Dir6 dir;
};

struct AttackCommand {
	Ref<Unit> attacker;
	//Ref<Unit> defender;
	Dir6 dir;
};

struct FlexCommand {
	Ref<Unit> unit;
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

struct MoveList
{
	Ref<Unit> unit;
	Pos strart, end;
	std::vector<Dir6> path;
};

struct GameCommand
{
	template<typename T>
	GameCommand(const T& cmd)
		: command{cmd}
	{}


	std::variant<
		MoveCommand,
		MoveDirectCommand,
		AttackCommand,
		FlexCommand,
		FortifyCommand,
		RoadCommand,
		EndTurnCommand
	> command;
};

}

