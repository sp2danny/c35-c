
#pragma once

#include "pch.hpp"

#include <alib.hpp>

#include "Common.h"
#include "Repository.h"
#include "FrameSystem.h"
#include "Unit.h"
#include "Forwards.h"

namespace C35
{

class Board;

struct Player : RepositoryBase<Player>
{

	UC color;
	//short ha = 0;

	//City* capital;

	static Ref<Player> Make(UC,bool,std::string);

	Ref<Player> me;

	Ref<Unit> Spawn(std::string_view, Pos);

	std::vector<Ref<Player>> met;

	std::vector<Ref<Unit>> units;
	Ref<Unit> active;

	int  gold;
	bool isbarb;
	bool pak;
	int spawnBonus = 0;

	static std::vector<Ref<Player>> All();

friend
	struct RepositoryBase<Player>;

//protected:
	Player(UC col, bool pak);

};

struct Players : DisplayObject
{
	void Init();

	void Display(sf::RenderWindow&) override;

	void Update(int) override;

	bool ParseInput(sf::Event&) override;

	void Clear();


	Ref<Player> atTurn;

private:

	alib::CIS playerDot;
	alib::CIS playerDotActive;

};

inline Players players;


}  // namespace C35
