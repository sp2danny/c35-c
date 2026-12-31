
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

	void AnimateMovement(const MoveList& ml);

	void AnimateBattle(const CombatResult& cr);


private:

	bool buisy = false;

	struct Atom {
		Pos start;
		Pos end;
		Ref<Unit> unit;
		std::string_view name;
		Dir6 dir;
	};

	std::vector<Atom> queue;

};

inline Conductor conductor;

} // namespace
