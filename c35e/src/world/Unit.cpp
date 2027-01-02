
#include "pch.hpp"

#include "Unit.h"
#include "Player.h"

// ****************
// *** UnitType ***
// ****************

// ************
// *** Unit ***
// ************

auto C35::Unit::fromtype(std::string_view n) -> int
{
	int utix = UnitType::lookup(n);
	if (!utix) return 0;
	UnitType& ut  = *UnitType::lookup(utix);
	int uix = create();
	if (!uix) return 0;
	Unit& u    = *lookup(uix);
	u.ut       = ut.ref();
	u.stats.a  = ut.base.a;
	u.stats.d  = ut.base.d;
	u.stats.mr = u.stats.m = ut.base.m;
	u.stats.hr = u.stats.h = ut.base.h;
	u.xp = u.lev = 0;
	/*
	u.currently.facing = d6_downleft;
	u.currently.unit = Ref<Unit>(uix);
	u.currently.action = UnitAction::none;
	*/
	return uix;
}

bool C35::Unit::canMove() const
{
	return
		(!buisy) &&
		(stats.mr > 0) ;
}


void C35::Unit::unloadBase(std::string un)
{
	if (un.empty())
	{
		for (auto&& ac : cache)
			ac.second.UnloadBase();
	}
	else
	{
		for (auto&& ac : cache)
			if (ac.first==un)
				ac.second.UnloadBase();
	}
}

void C35::Unit::instance(UC col, /*short ha,*/ std::string_view anim)
{
	std::string name = ut->name();

	std::string uname = name;

	//if (ha<0)
	//	name += std::to_string(ha);
	//if (ha>0)
	//	name += "+" + std::to_string(ha);

	auto iter = cache.find(name);

	if (iter == cache.end())
	{
		iter = cache.try_emplace(name).first;
		iter->second.Load("img/units/" + uname + ".fzac");
		auto fort = iter->second.Have("fortify");
		if (fort)
		{
			int i, n = fort->Count();
			for (i = 0; i < n; ++i)
			{
				auto& var  = fort->Get(i);
				auto  dirs = var.AllDirs();
				for (auto d : dirs)
				{
					auto& ba = var.Get(d);
					ba.SetRep(false);
				}
			}
		}
	}

	//if (ha)
	//	iter->second.Adjust(ha);
	iter->second.Instance(col);

	refl = iter->second.Refl(std::string(anim), 225, col);
}

/*
void C35::Unit::instance(UC col, std::string_view anim)
{
	instance(col, 0, anim);
}
*/

void C35::Unit::face(Dir6 dir6)
{
	std::string name = ut->name();
	auto iter = cache.find(name);
	assert(iter != cache.end());

	UC col = owner ? owner->color : 0;

	short dir = 0;

	switch (dir6)
	{
		case d6_right:     dir =   0; break;
		case d6_upright:   dir =  60; break;
		case d6_upleft:    dir = 120; break;
		case d6_left:      dir = 180; break;
		case d6_downleft:  dir = 240; break;
		case d6_downright: dir = 300; break;
		default: break;
	}

	std::string action = "idle";
	/*
	switch (currently.action)
	{
		case UnitAction::movedirect:
		case UnitAction::move:
			action = "walk";
			break;
		case UnitAction::attack:
			action = "attack";
			break;
		case UnitAction::sentry:
			action = "fortify";
			break;
		case UnitAction::working:
			action = "road";
			break;
		case UnitAction::none:
		case UnitAction::sleeping:
		default:
			action = "idle";
			break;
	}
	*/

	int fn = refl.getat();
	refl = iter->second.Refl(action, dir, col);
	refl.setat(fn);

}

void C35::Unit::set(std::string_view anim, short dir)
{
	std::string name = ut->name();

	/*
	auto ha = owner ? owner->ha : 0;

	if (ha<0)
		name += std::to_string(ha);
	if (ha>0)
		name += "+" + std::to_string(ha);
	*/

	auto iter = cache.find(name);
	assert(iter != cache.end());

	refl = iter->second.Refl(anim, dir, owner ? owner->color : 0);
}

#define ALL MakeWarrior(), MakeWorker(), MakeSettler(), MakePikeman(), MakeHorseman(), MakeArcher(), MakeArmy()

namespace C35 {
	void ALL;
	void AddA(UnitType& ut, AbilityType type)
	{
		ut.available.insert(type);
	}
}

void C35::MakeUnits()
{
	ALL;
}

void CombatUnit(C35::UnitType& ut)
{
	AddA(ut, C35::AbilityType::Move);
	AddA(ut, C35::AbilityType::Attack);
	AddA(ut, C35::AbilityType::Fortify);
}

void C35::MakeArmy()
{
	int       id = UnitType::create();
	UnitType& ut = *UnitType::lookup(id);

	ut.name()  = "Army";
	ut.primary = UnitType::off;
	ut.base    = {4, 3, 9, 11};
	CombatUnit(ut);
}

void C35::MakeArcher()
{
	int       id = UnitType::create();
	UnitType& ut = *UnitType::lookup(id);

	ut.name()  = "Archer";
	ut.primary = UnitType::off;
	ut.base    = {2, 1, 3, 3};
	CombatUnit(ut);
}

void C35::MakeWarrior()
{
	int       id = UnitType::create();
	UnitType& ut = *UnitType::lookup(id);

	ut.name()  = "Warrior";
	ut.primary = UnitType::off;
	ut.base    = {1, 1, 3, 3};
	CombatUnit(ut);
}

void C35::MakeWorker()
{
	int       id = UnitType::create();
	UnitType& ut = *UnitType::lookup(id);

	ut.name()  = "Worker";
	ut.primary = UnitType::none;
	ut.base    = {0, 0, 3, 0};
	AddA(ut, AbilityType::Move);
	AddA(ut, AbilityType::Fortify);
	AddA(ut, AbilityType::Work);
}

void C35::MakeSettler()
{
	int       id = UnitType::create();
	UnitType& ut = *UnitType::lookup(id);

	ut.name()  = "Settler";
	ut.primary = UnitType::none;
	ut.base    = {0, 0, 3, 0};
	AddA(ut, AbilityType::Move);
	AddA(ut, AbilityType::Fortify);
	AddA(ut, AbilityType::Found);
}

void C35::MakePikeman()
{
	int       id = UnitType::create();
	UnitType& ut = *UnitType::lookup(id);

	ut.name()  = "Pikeman";
	ut.primary = UnitType::def;
	ut.base    = {1, 3, 3, 3};
	CombatUnit(ut);
}

void C35::MakeHorseman()
{
	int       id = UnitType::create();
	UnitType& ut = *UnitType::lookup(id);

	ut.name()  = "Horseman";
	ut.primary = UnitType::off;
	ut.base    = {2, 1, 6, 3};
	CombatUnit(ut);
}

