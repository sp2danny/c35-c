
#pragma once

#include "pch.hpp"

#include "Common.h"
#include "Unit.h"
#include "Player.h"
#include "Unit.h"

namespace C35
{

typedef unsigned short USh;

// masks
const USh road = 1;

const USh river_upright   = 64;
const USh river_right     = 128;
const USh river_downright = 256;

// cover
const USh forest = 1;
const USh jungle = 2;
const USh mine   = 3;
const USh irri   = 4;

// tiles
const USh grass  = 1;
const USh plains = 3;
const USh hill   = 7;
const USh coast  = 9;
const USh sea    = 10;

struct HexCore
{
	USh tile, cover, mask;
	UC  flavor;
	int x, y;
	int px, py;
	UC  resource;

	bool handled = false;

	Pos pos() const { return {x,y}; }

	//Ref<Player> owner;
	//City*   city;

	bool Roaded() const;
	bool IsLand() const;
	bool IsSea() const;
	bool IsRivered(Dir6) const;
	bool HaveCover() const;

	void AddU(Ref<Unit>);
	void RemU(Ref<Unit>);
	std::vector<Ref<Unit>> units;

	void Update(int);

	void Clr()
	{
		tile = cover = mask = 0;
		flavor = resource = 0;
		//owner = nullptr;
		//city = nullptr;
	}

	HexCore* neigh[d6_end];

private:
};

}  // namespace C35

