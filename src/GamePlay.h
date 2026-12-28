
#pragma once

#include "pch.hpp"

#include <alib.hpp>

#include "Common.h"
#include "Hexagon.h"
#include "Repository.h"
#include "Board.h"
#include "Action.h"

namespace C35
{

struct GamePlay : InputTarget, UpdateTarget
{

	static GamePlay game;


	enum CurrentState {
		unitSelected,
		citySelected,
		notAtTurn,
		inReplay
	};

	CurrentState currently();

	Ref<Unit> unit();

	std::vector<Ref<Action>> avail();

	void Update(int) override;

	bool ParseInput(sf::Event&) override;

private:
	GamePlay();

};

}


