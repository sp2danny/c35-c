
#include "pch.hpp"

#include <cassert>

#include "Player.h"
#include "DLog.h"
#include "Board.h"

auto C35::Player::Make(UC col,bool pak,std::string nam)
	-> Ref<Player>
{
	auto ref = Player::lookup(Player::create(col, pak))->ref();
	ref->me = ref;
	ref->name() = nam;

	return ref;
}

auto C35::Player::Spawn(std::string_view type, Pos pos)
	-> Ref<Unit>
{
	if (pos.x < 0 || pos.x >= board.w || pos.y < 0 || pos.y >= board.h) {
		Log::Message(Log::sError, "spawn outside map");
		return {};
	}

	int id = Unit::fromtype(type);
	if (!id) {
		Log::Message(Log::sError, "unknown unit type");
		return {};
	};

	Unit& unit = *Unit::lookup(id);
	HCP hx = board.At(pos.x, pos.y);
	Ref<Unit> ref = unit.ref();

	if (!hx) {
		Log::Message(Log::sError, "spawn outside map");
		return {};
	}

	unit.x     = pos.x;
	unit.y     = pos.y;
	unit.owner = me;
	unit.at    = hx;

	unit.stats.h  += spawnBonus;
	unit.stats.hr += spawnBonus;

	unit.name() = type;

	unit.instance(color);
	hx->AddU(ref);

	units.push_back(ref);

	return ref;
}


auto C35::Player::All()
	-> std::vector<Ref<Player>>
{
	std::vector<Ref<Player>> a;
	a.reserve(tab().size());
	for (auto&& p : tab())
	{
		auto& pp = const_cast<Player&>(p.second);
		a.push_back(pp.ref());
	}
	return a;
}


C35::Player::Player(UC col, bool pak)
	: color(col), pak(pak)
{
	isbarb = false;
	gold = 10;
}

// ----------------------------------------------------------------------------

void C35::Players::Clear()
{
	playerDot.Clear();
	playerDotActive.Clear();
	Player::clear();
}

void C35::Players::Init()
{
	playerDot.Load("img/pdot.cis");
	playerDotActive.Load("img/pdot_active.cis");
}

void C35::Players::Display(sf::RenderWindow& rw)
{
	int y = 0, h = rw.getSize().y;

	for (auto p : Player::All())
	{
		y += 50;

		auto& dot = (p == atTurn) ? playerDotActive : playerDot;
		auto r = dot.Refl(p->color);		
		//auto r = playerDot.Refl(p->color);
		r.setPosition({50.f, float(h-y)});
		r.draw(rw, {});
	}

}

void C35::Players::Update(int)
{

}

bool C35::Players::ParseInput(sf::Event&)
{
	return false;
}

