
#pragma once

#include "pch.hpp"

#include <alib.hpp>

#include "Common.h"
#include "Hexagon.h"
#include "Repository.h"
#include "FrameSystem.h"

namespace C35
{

class Board : DisplayObject
{
public:
	Board() = default;

	int w, h;
	int ox=0, oy=0;

	std::vector<HexCore> map;

	NOP  <HexCore> At(int, int);
	NOP  <HexCore> At(Pos p) { return At(p.x, p.y); }
	NOPC <HexCore> At(int x, int y) const { return const_cast<Board*>(this)->At(x, y); }
	NOP  <HexCore> Pix(int, int);

	void Randomize(int, int);
	void Load(std::istream&);
	void Save(std::ostream&) const;

	void Instance();
	void Display(sf::RenderWindow&) override;

	//Ref<Unit> Spawn(std::string_view, Ref<Player>, Pos);

	void Update(int) override;

	bool ParseInput(sf::Event&) override;

	HexCore* mouseover = nullptr;

	RNG& getRng() { return rng; }

	void Clear();

private:

	
	float dx = 0, dy = 0;
	float iox, ioy;

	RNG rng;

	void MapN(bool = true);

	alib::AD tiles;
	alib::AD roads;

	alib::CIS mo;
	alib::Refl mor;

};

inline Board board;

}  // namespace C35
