
#include "pch.hpp"

// ---------------------------------------------------------------------------

#include "Hexagon.h"

#include "DLog.h"

// ***************
// *** HexCore ***
// ***************

void C35::HexCore::AddU(Ref<Unit> u)
{
	auto itr = std::find(units.begin(), units.end(), u);
	if (itr == units.end())
		units.push_back(u);
	else
		Log::Message(Log::sError, "hex unit double add");

	u->at = this;

	int ux = u->x;
	int uy = u->y;
	Player* p = u->owner;

	for (Ref<Unit> uu : units)
	{
		if (uu->owner == p) continue;
		if (uu->x != ux) continue;
		if (uu->y != uy) continue;

		Log::Message(Log::sError, "hex unit owner mismatch");

	}
}

void C35::HexCore::RemU(Ref<Unit> u)
{
	auto itr = std::find(units.begin(), units.end(), u);
	if (itr != units.end())
		units.erase(itr);
}

bool C35::HexCore::Roaded() const
{
	return /*city ||*/ (mask & road);
}

bool C35::HexCore::IsLand() const
{
	//if (city)
	//	return true;
	switch (tile)
	{
	case sea:
	case coast:
		return false;
	default:
		return true;
	}
}

bool C35::HexCore::IsSea() const
{
	//if (city)
	//	return true;
	switch (tile)
	{
	case coast:
	case sea:
		return true;
	default:
		return false;
	}
}

bool C35::HexCore::IsRivered(Dir6 d) const 
{
	HexCore* n;
	switch (d)
	{
	case d6_upright:
		return mask & river_upright;
	case d6_right:
		return mask & river_right;
	case d6_downright:
		return mask & river_downright;
	case d6_downleft:
		n = neigh[d];
		return n && (n->mask & river_upright);
	case d6_left:
		n = neigh[d];
		return n && (n->mask & river_right);
	case d6_upleft:
		n = neigh[d];
		return n && (n->mask & river_downright);
	default:
		return false;
	}
}

bool C35::HexCore::HaveCover() const
{
	return cover != 0;
}

void C35::HexCore::Update([[maybe_unused]] int ms)
{
	for (auto&& u : units)
		u->refl.Update(ms);
}

