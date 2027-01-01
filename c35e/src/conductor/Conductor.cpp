
#include "pch.hpp"

#include "Conductor.h"

#include "Board.h"
#include "DLog.h"
#include "MapView.h"

C35::Conductor::Conductor() = default;

C35::Conductor::~Conductor() = default;

void C35::Conductor::Init() {}


float lerp(int a, int b, float f)
{
	return a + (b-a)*f;
}

void C35::Conductor::Display(sf::RenderWindow& rw)
{
	if (!buisy) return;

	Ref<Unit> ru = current.unit;
	Unit& u = *ru;
	short deg = Degree[current.dir];

	u.instance(u.owner->color, current.name);
	u.set(current.name, deg);
	u.refl.setatf(progress);

	float x = lerp(hb->px, he->px, progress);
	float y = lerp(hb->py, he->py, progress);

	u.refl.setPosition({x-board.ox, y-board.oy});
	rw.draw(u.refl);

	if (cb)
	{
		if (ru != u1)
		{
			float x = board.At(p1)->px;
			float y = board.At(p1)->py;
			u1->refl.setatf(progress);
			u1->refl.setPosition({x-board.ox, y-board.oy});
			rw.draw(u1->refl);
		}
		if (ru != u2)
		{
			float x = board.At(p2)->px;
			float y = board.At(p2)->py;
			u2->refl.setatf(progress);
			u2->refl.setPosition({x-board.ox, y-board.oy});
			rw.draw(u2->refl);
		}
	}

}

float move_time = 1.15f;

bool C35::Conductor::takenext(bool clr)
{
	if (queue.empty())
		return false;

	current = queue.front();
	queue.pop_front();

	if (current.at != Atom::anim)
	{
		if (current.at == Atom::pbsa)
		{
			Pos p = current.start;
			HCP h = board.At(p);
			auto u = current.unit;
			h->AddU(u);
			u->set(current.name, Degree[current.dir]);
		}
		else if (current.at == Atom::sel)
		{
			auto u = current.unit;
			gui.Select(u);
		}
		else if (current.at == Atom::cb)
		{
			board.At(p1 = current.start)->handled = true;
			board.At(p2 = current.end)->handled = true;
			cb = true;
			u1 = current.unit;
			u2 = current.u2;
		}
		else if (current.at == Atom::ucb)
		{
			board.At(current.start)->handled = false;
			board.At(current.end)->handled = false;
			cb = false;
		}
		else if (current.at == Atom::si)
		{
			current.unit->set("idle", Degree[current.dir]);
		}
		else
		{
			Log::Message(Log::sError, "unknown atom type");
		}
		return takenext(clr);
	}

	if (clr) progress = 0.f;

	hb = board.At(current.start);
	he = board.At(current.end);

	return true;
}

void C35::Conductor::Update(int ms)
{

	if (!buisy)
		buisy = takenext(true);

	if (!buisy) return;

	progress += (ms/1000.0f) / move_time;
	if (progress > 1.0f)
	{
		buisy = takenext(false);
		progress -= 1.f;
	}

	if (!buisy)
	{
		//for (auto p : handled)
		//	board.At(p)->handled = false;
		//handled.clear();
	}
}

bool C35::Conductor::ParseInput(sf::Event&)
{
	return false;
}

void C35::Conductor::Clear()
{
	queue.clear();
	buisy = false;
}

bool C35::Conductor::Buisy() const
{
	return buisy;
}

void C35::Conductor::AnimateMovement(const MoveList& ml, bool sel)
{
	Pos at = ml.start;
	Atom a;
	a.unit = ml.unit;
	a.name = "walk";
	for (Dir6 d : ml.path)
	{
		a.start = at;
		Pos nxt = board.At(at)->neigh[d]->pos();
		a.end = nxt;
		a.dir = d;
		queue.push_back(a);
		at = nxt;
	}
	if (at != ml.end)
		Log::Message(Log::sError, "path error");
	a.start = ml.end;
	a.name = "idle";
	a.at = Atom::pbsa;
	queue.push_back(a);
	if (sel) {
		a.at = Atom::sel;
		queue.push_back(a);
	}

}

void C35::Conductor::AnimateBattle(Ref<Unit> att, Ref<Unit> def, Dir6 d, const CombatResult& cr)
{
	Atom a;

	bool sel = gui.Selected() == att;

	Pos ap = att->at->pos();
	Pos dp = def->at->pos();

	a.at = Atom::cb;
	a.start = ap;
	a.end = dp;
	a.unit = att;
	a.u2 = def;

	queue.push_back(a);

	a.at = Atom::anim;
	a.name = "attack";
	for (auto r : cr.rounds)
	{
		if (r == defW)
		{
			a.at = Atom::anim;
			a.start = a.end = dp;
			a.unit = def;
			a.dir = other(d);
			queue.push_back(a);
			a.at = Atom::si;
			queue.push_back(a);
		} else {
			a.at = Atom::anim;
			a.start = a.end = ap;
			a.unit = att;
			a.dir = d;
			queue.push_back(a);
			a.at = Atom::si;
			queue.push_back(a);
		}

	};

	a.at = Atom::anim;
	if (cr.attackerHP == 0)
	{
		a.start = a.end = ap;
		a.unit = att;
		a.name = "death";
		a.dir = d;
		queue.push_back(a);
	}
	if (cr.defenderHP == 0)
	{
		a.start = a.end = dp;
		a.unit = def;
		a.name = "death";
		a.dir = other(d);
		queue.push_back(a);
	}

	if (sel && cr.attackerHP)
	{
		a.unit = att;
		a.at = Atom::sel;
		queue.push_back(a);
	}


	a.at = Atom::ucb;
	a.start = ap;
	a.end = dp;

	queue.push_back(a);

}


