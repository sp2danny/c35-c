
#pragma once

#include "pch.hpp"

#include <alib.hpp>

#include "Common.h"
#include "Hexagon.h"
#include "Repository.h"

namespace C35
{

class Board
{
public:
	int w, h;
	int ox=0, oy=0;

	std::vector<HexCore> map;

	NOP<HexCore>       At(int, int);
	NOP<const HexCore> At(int x, int y) const { return const_cast<Board*>(this)->At(x, y); }
	NOP<HexCore>       Pix(int, int);

	void Randomize(int, int);
	void Load(std::istream&);
	void Save(std::ostream&) const;

	void Instance();
	void Display(sf::RenderWindow&);

	Ref<Unit> Spawn(std::string_view, Ref<Player>, Pos);

	void Update(int);

	void Activate(Ref<Unit>);
	Ref<Unit> Active();

	void Cycle(int,int);
	void Cycle();

	HexCore* mouseover;
	alib::Refl mor; // Mouse Over Reflection

	RNG& getRng() { return rng; }

	void Clear() { active.Clear(); }

friend
	struct GamePlay;

private:

	RNG rng;

	Ref<Unit> active;

	void MapN(bool = true);

	alib::AD tiles;
	alib::CIS mo;
	alib::AD roads;
};

extern Board board;

}  // namespace C35
