
#include "pch.hpp"

#include "GameEngine.h"
#include "Hexagon.h"
#include "DLog.h"
#include "MapView.h"
#include "Conductor.h"


auto C35::GameEngine::Execute(const GameCommand& command)
	-> CommandResult
{
    return std::visit([this](auto value) { return iExecute(value); }, command.command);
}

auto C35::GameEngine::NIY()
	-> CommandResult
{
	Log::Message(Log::sWarning, "Not implemented");

	return {false, "Not implemented", {}};
}

auto C35::GameEngine::iExecute([[maybe_unused]] MoveCommand command)
	-> CommandResult
{
    auto u = command.unit;
    if (!u) return {false, "no unit", std::nullopt };

	auto src = u->at;
	if (!src) return {false, "orphaned unit", std::nullopt };

    return {};
}

auto C35::GameEngine::iExecute(MoveDirectCommand command)
	-> CommandResult
{
	auto u = command.unit;
	if (!u) return {false, "no unit", std::nullopt };

	if (u->stats.mr == 0) return {false, "unit oom", std::nullopt };

	auto src = u->at;
	if (!src) return {false, "orphaned unit", std::nullopt };

	auto trg = src->neigh[command.dir];
	if (!trg) return {false, "neighbour missing", std::nullopt };

	bool roaded = true;

	roaded &= src->Roaded();
	roaded &= trg->Roaded();

	int mc = 0;
	if (roaded) {
		mc = 1;
	} else {
		switch (trg->tile)
		{
			case grass:
			case plains:
				mc = 3;
				break;
			case hill:
				mc = 6;
				break;
			default:
				Log::Message(Log::sError, "cant go there");
		}
	}

	//u->currently.facing = command.dir;
	u->face(command.dir);

	if (mc > u->stats.mr)
		u->stats.mr = 0;
	else
		u->stats.mr -= mc;

	src->RemU(u);
	//trg->AddU(u);

	bool sel = false;
	if (gui.Selected() == u)
	{
		sel = true;
		src->handled = false;
		//trg->handled = true;
	}

	u->x = trg->x;
	u->y = trg->y;
	u->at = trg;

	{
		MoveList ml;
		ml.unit = u;
		ml.start = src->pos();
		ml.end = trg->pos();
		ml.path.push_back(command.dir);
		conductor.AnimateMovement(ml, sel);
	}

	return
		{
			true,
			"movement complete",
			std::nullopt
		};

}

auto C35::GameEngine::iExecute(FlexCommand command)
	-> CommandResult
{
    auto u = command.unit;
    if (!u) return {false, "no unit", std::nullopt };
	auto src = u->at;
	if (!src) return {false, "orphaned unit", std::nullopt };
	auto trg = src->neigh[command.dir];
	if (!trg) return {false, "neighbour missing", std::nullopt };

	if (trg->units.empty())
		return Execute(MoveDirectCommand{u,command.dir});

	bool wu = false;
	for (auto eu : trg->units)
	{
		if (u->owner != eu->owner)
			wu = true;
	}

	if (!wu)
		return Execute(MoveDirectCommand{u, command.dir});
	else
		return Execute(AttackCommand{u, command.dir});
}


auto C35::GameEngine::iExecute(AttackCommand command)
	-> CommandResult
{
	auto attacker = command.attacker;

	if (!attacker || !attacker->at || !attacker->owner || !attacker->stats.hr || !attacker->stats.a)
		return {false, "Invalid attacker", {}};
	if (command.dir < d6_beg || command.dir >= d6_end)
		return {false, "Invalid direction", {}};

	auto* target = attacker->at->neigh[command.dir];
	if (!target) return {false, "No target tile", {}};

	Ref<Unit> defender;
	int score = -1;
	for (auto unit : target->units) {
		if (!unit || !unit->owner || unit->owner == attacker->owner || !unit->stats.hr) continue;
		int candidate = unit->stats.d + unit->stats.hr;
		if (candidate > score) { defender = unit; score = candidate; }
	}

	if (!defender) return {false, "No enemy defender", {}};

	attacker->face(command.dir);
	defender->face(other(command.dir));

	auto res = CombatSystem::Resolve(attacker->stats.a, defender->stats.d, attacker->stats.hr, defender->stats.hr, rng);

	attacker->stats.hr = res.attackerHP;
	defender->stats.hr = res.defenderHP;

	if (attacker->stats.mr <= 3)
		attacker->stats.mr = 0;
	else
		attacker->stats.mr -= 3;

	if (res.attackerHP == 0)
	{
		attacker->at->RemU(attacker);
		attacker->dead = true;
		if (gui.Selected() == attacker)
			gui.Select({});
    }
	if (res.defenderHP == 0)
	{
		defender->at->RemU(defender);
		defender->dead = true;
	}


	conductor.AnimateBattle(attacker, defender, command.dir, res);


	return {true, "", res};
}


auto C35::GameEngine::iExecute(EndTurnCommand)
	-> CommandResult
{
	// clear dead units, restore movement, heal

	for (auto p : Player::All() )
	{
		auto itr = p->units.begin();
		while (itr != p->units.end())
		{
			auto u = *itr;
			if (u->dead)
			{
				itr = p->units.erase(itr);
			} else {
				u->stats.mr = u->stats.m;
				if (u->stats.hr < u->stats.h)
					u->stats.hr += 1;
				++itr;
			}
		}

	}

	return {true, "", {}};
}



