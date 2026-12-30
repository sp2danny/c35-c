
#pragma once

#include "pch.hpp"

#include <alib.hpp>

#include "Common.h"
#include "Repository.h"
#include "ActionType.h"
#include "UnitAction.h"

namespace C35
{

struct UnitType : RepositoryBase<UnitType>
{
	enum { none, off, def } primary;
	struct
	{
		UC a, d, m, h;
	} base;
	std::vector<ActionType> available;
};

struct HexCore;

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

	Player* owner;
	HexCore* at;

	static int fromtype(std::string_view);

	void instance(UC, std::string_view = "idle");
	//void instance(UC, short, std::string_view = "idle");
	void set(std::string_view, short=225);

	void face(Dir6);

	bool canMove() const;

	alib::Refl refl;
	static void clearcache() { cache.clear(); }

	static void unloadBase(std::string = "");

	UnitAction currently;

private:
	inline static std::map<std::string, alib::AC> cache;
};

extern void MakeUnits();

}  // namespace C35
