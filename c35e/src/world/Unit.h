
#pragma once

#include "pch.hpp"

#include <alib.hpp>

#include "Common.h"
#include "Repository.h"
#include "UnitAbility.h"
#include "Forwards.h"

namespace C35
{

enum class AbilityType { Move, Attack, Fortify, Found, Work };

extern std::string_view ActionName(AbilityType type)

struct UnitType : RepositoryBase<UnitType>
{
	enum { none, off, def } primary;
	struct
	{
		UC a, d, m, h;
	} base;
	std::set<AbilityType> available;
};

struct Unit : RepositoryBase<Unit>
{
	Ref<UnitType> ut;

	UnitType& base() { return *ut; }
	struct
	{
		UC a, d, m, mr, h, hr;
	} stats;
	int xp, lev;
	int x, y;

	bool dead = false;

	Ref<Player> owner;
	HCP at;

	static int fromtype(std::string_view);

	void instance(UC, std::string_view = "idle");
	//void instance(UC, short, std::string_view = "idle");
	void set(std::string_view, short=225);

	void face(Dir6);

	bool canMove() const;

	alib::Refl refl;
	static void clearcache() { cache.clear(); }

	static void unloadBase(std::string = "");

	bool buisy = false;
	//bool handled = false;
	// UnitAction currently;

private:
	inline static std::map<std::string, alib::AC> cache;
};

extern void MakeUnits();

}  // namespace C35
