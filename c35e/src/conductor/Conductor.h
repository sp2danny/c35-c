
#pragma once

#include "pch.hpp"

#include "Common.h"
#include "Unit.h"
#include "FrameSystem.h"
#include "Combat.h"
#include "Command.h"

namespace C35
{

class Conductor : DisplayObject
{
public:

	Conductor();
	~Conductor();

	void Init();

	void Display(sf::RenderWindow&) override;

	void Update(int) override;

	bool ParseInput(sf::Event&) override;

	void Clear();

	bool Buisy() const;

	void AnimateMovement(const MoveList&, bool);

	//void AnimateBattle(const CombatResult& cr);
	void AnimateBattle(Ref<Unit> att, Ref<Unit> def, Dir6 d, const CombatResult& cr);


private:

	bool takenext(bool);

	bool buisy = false;

	struct Atom {
		enum AT { anim, pbsa, sel, cb, ucb, si } at = anim;
		Pos start;
		Pos end;
		Ref<Unit> unit, u2;
		std::string_view name;
		Dir6 dir;
	};

	std::deque<Atom> queue;
	Atom current;
	float progress;

	HCP hb, he;

	bool cb = false;
	Ref<Unit> u1, u2;
	Pos p1, p2;

};

inline Conductor conductor;

} // namespace
