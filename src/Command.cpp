
#include "pch.hpp"

#include "Command.h"

#include <cassert>

#include "Board.h"
#include "Unit.h"
#include "DLog.h"

namespace C35
{

void Execute(MoveCommand);
void Execute(AttackCommand);
void Execute(FortifyCommand);
void Execute(RoadCommand);
void Execute(EndTurnCommand);


void GameCommand::Execute()
{
	std::visit( [](const auto& value){ C35::Execute(value); }, command);
}

void Test()
{
	Ref<Unit> unit;
	Pos dest;

	GameCommand gc1{ MoveCommand{unit,dest} };
}


void Execute(MoveCommand) {}

void Execute(AttackCommand ac)
{
	Ref<Unit> att = ac.attacker;
	HexCore* apos = att->at;
	Dir6 adir = ac.dir;
	HexCore* dpos  = apos->neigh[adir];

	//std::vector<Ref<Unit>> units;

	Ref<Unit> def;
	int defscore = 0;
	for (auto u : dpos->units)
	{
		int ds = u->stats.d + u->stats.hr;
		if (ds > defscore)
		{
			defscore = ds;
			def = u;
		}
	}

	if (!def)
		Log::Message(Log::sError, "Attacking nothing"s);



	// begin the rounds

	int att_p = att->stats.a;
	int def_p = def->stats.d;

	auto& rng = Game().getRng();

	while (true)
	{
		if (att->stats.hr == 0) break;
		if (def->stats.hr == 0) break;

		int roll = rng.Get(att_p + def_p);

		if (roll < att_p)
		{
			// attacker won one round
			def->stats.hr -= 1;
		} else {
			// defender won one round
			att->stats.hr -= 1;
		}

	}

}

void Execute(FortifyCommand) {}
void Execute(RoadCommand) {}
void Execute(EndTurnCommand) {}


}


