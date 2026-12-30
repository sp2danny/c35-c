
#pragma once

#include "pch.hpp"

#include <alib.hpp>

#include "Common.h"
#include "Repository.h"
#include "FrameSystem.h"
#include "Minimap.h"
#include "Action.h"
#include "GamePlay.h"
#include "Player.h"

namespace C35
{

struct MapGui : public Frame
{
	explicit MapGui(GamePlay& gameplay);
	~MapGui();

	virtual void Display(sf::RenderWindow&) override;
	virtual bool ParseInput(sf::Event&) override;
	virtual void Update(int) override;
	virtual bool Done() const override;

	struct
	{
		bool minimap, advisors, replay, unitaction, diplomacy, portrait;
	} show{}, enabled{};

	std::vector<Ref<Action>> actionGroupSystem;
	std::vector<Ref<Action>> actionGroupMap;
	std::vector<Ref<Action>> actionGroupUnit;

	Ref<Player> pak;

	void Recalc() { mm.Recalc(); }

	void atTurn(Ref<Player> p);

private:
	Ref<Player> pat;
	GamePlay& gameplay;
	Ref<Unit> lastSelection;
	void SyncActions();
	alib::BA minimap, portrait;
	alib::AC advisors, replay, diplomacy;
	Minimap mm;
	int mx, my;

	struct Data;
	std::unique_ptr<Data> gui;
};

}  // namespace C35
