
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
	MapGui() = default;
	~MapGui();

	void Init();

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
	Ref<Unit> lastSelection;
	void SyncActions();
	alib::BA minimap, portrait;
	alib::AC advisors, replay, diplomacy;
	int mx, my;

	sf::Font   font;
	std::unique_ptr<sf::Text> text;
	alib::CIS  box, circ;
	alib::Refl boxr, circr;
	alib::Refl dbg_box;
	int        bw, bh;

	struct MoveBox {

		alib::CIS dirs[6];


		sf::Vector2f cl;

		sf::Vector2f bp[6];

		bool hl[6] = {0};

		float bsz;

	} moveBox;

};

inline MapGui gui;

}  // namespace C35
