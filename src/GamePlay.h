
#pragma once

#include <optional>

#include <alib.hpp>

#include "Common.h"
#include "Hexagon.h"
#include "Repository.h"
#include "Board.h"
#include "Action.h"

namespace C35
{
	class GamePlay
	{
	public:
		GamePlay();

		enum CurrentState {
			unitSelected,
			citySelected,
			notAtTurn,
			inReplay
		};

		bool parseInput(sf::Event& e);

		CurrentState currently();

		ref<Unit> unit();

		std::vector<ref<Action>> avail();

		void Update(int);

	};
}


