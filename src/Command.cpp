
#include "Command.h"

namespace C35
{

void Execute(const MoveCommand&);
void Execute(const AttackCommand&);
void Execute(const FortifyCommand&);
void Execute(const RoadCommand&);
void Execute(const EndTurnCommand&);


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


void Execute(const MoveCommand&) {}
void Execute(const AttackCommand&) {}
void Execute(const FortifyCommand&) {}
void Execute(const RoadCommand&) {}
void Execute(const EndTurnCommand&) {}


}


