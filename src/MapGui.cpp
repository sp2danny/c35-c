
#include "pch.hpp"

#include "MapGui.h"

#include <alib.hpp>

#include "Common.h"
#include "Unit.h"
#include "Hexagon.h"
#include "Minimap.h"
#include "Board.h"
#include "DLog.h"

struct C35::MapGui::Data
{
	sf::Font   font;
	std::unique_ptr<sf::Text> text;
	alib::CIS  box, circ;
	alib::Refl boxr, circr;
	alib::Refl dbg_box;
	int        bw, bh;
};

C35::MapGui::~MapGui() = default;

C35::MapGui::MapGui() : mm(25, 25)
{
	gui = std::make_unique<Data>();

	(void)gui->font.openFromFile("arial.ttf");
	gui->text = std::make_unique<sf::Text>(gui->font, " ");
	gui->box.LoadBMP("img/uib.bmp", {255, 0, 255}, 0, 0);
	gui->box.Instance(0);
	gui->boxr = gui->box.Refl(0);
	gui->bw   = gui->box.Width();
	gui->bh   = gui->box.Height();
	gui->boxr.setPosition({(float)WW - gui->bw, (float)HH - gui->bh});

	#ifndef NDEBUG

	gui->dbg_box = gui->box.Refl(0);
	gui->dbg_box.setPosition({(float)WW - gui->bw, (float)HH - 2*gui->bh});

	#endif

	gui->box.UnloadBase();

	gui->circ.LoadBMP("img/circ_g.bmp", {255, 0, 255}, 33, 21);
	gui->circ.Instance(0);
	gui->circr = gui->circ.Refl(0);

	show.minimap = enabled.minimap = true;
	show.unitaction = enabled.unitaction = true;
}

void C35::MapGui::Display(sf::RenderWindow& rw)
{
	rw.draw(gui->boxr);
	Board& brd = board;
	if (brd.Active())
	{
		Unit& u = *brd.Active();
		gui->text->setString(u.name());
		gui->text->setCharacterSize(18);
		gui->text->setStyle(sf::Text::Bold);
		gui->text->setFillColor(sf::Color::Black);
		auto bnds = gui->text->getLocalBounds();
		int  tw   = (int)bnds.size.x;

		gui->text->setPosition({WW - gui->bw + gui->bw / 2.0f - tw / 2.0f, HH - gui->bh + 12.0f});
		rw.draw(*gui->text);

		std::string stats = std::to_string(u.stats.a)  + "." + std::to_string(u.stats.d) + " "
		                  + std::to_string(u.stats.hr) + "/" + std::to_string(u.stats.h) + " "
		                  + std::to_string(u.stats.mr) + "/" + std::to_string(u.stats.m);

		gui->text->setString(stats);
		gui->text->setCharacterSize(14);
		gui->text->setStyle(0);
		gui->text->setFillColor(sf::Color::Black);
		bnds = gui->text->getLocalBounds();
		tw   = (int)bnds.size.x;

		gui->text->setPosition({WW - gui->bw + gui->bw / 2.0f - tw / 2.0f, HH - gui->bh + 30.0f});
		rw.draw(*gui->text);

		#ifndef NDEBUG

		rw.draw(gui->dbg_box);

		auto tail = Log::Tail(Log::sInfo /*Debug*/, 6);

		int i = 0;
		int xx = WW - gui->bw + 36;
		int yy = HH - 2*gui->bh + 14;
		int dy = gui->bh / 8;
		for (auto s : tail)
		{

			gui->text->setString(s);
			gui->text->setCharacterSize(14);
			gui->text->setStyle(0);
			gui->text->setFillColor(sf::Color::Black);

			gui->text->setPosition({(float)xx, (float)yy + i++*dy});

			rw.draw(*gui->text);

		}


		#endif

		auto hex = brd.Active()->at;
		if (hex)
		{
			sf::Vector2f pos((float)hex->px - brd.ox, (float)hex->py - brd.oy);
			gui->circr.setPosition(pos);
			rw.draw(gui->circr);

			auto r = brd.Active()->refl;
			r.setPosition(pos);
			rw.draw(r);
		}

		// int n = 0;
		for (auto&& a : brd.Active()->ut->available)
		{
			if (a->enabled && a->visible) rw.draw(a->refl);
			// auto r = a->button.Refl(0, 0);
			// r.setPosition((float)a->x, (float)a->y);
			// rw.draw(r);
		}
	}
	if (show.minimap) mm.Display(rw);
}

bool C35::MapGui::ParseInput(sf::Event& e)
{
	auto& b = board;

	if (const auto* mouseMoved = e.getIf<sf::Event::MouseMoved>())
	{
		mx = mouseMoved->position.x;
		my = mouseMoved->position.y;

		auto hx     = b.Pix(mx + b.ox, my + b.oy);
		b.mouseover = hx;
	}

	if (const auto* mousePressed = e.getIf<sf::Event::MouseButtonPressed>())
	{
		mx = mousePressed->position.x;
		my = mousePressed->position.y;

		if (mousePressed->button == sf::Mouse::Button::Left)
			if (b.mouseover)
			{
				if (b.mouseover->units.empty())
					b.mouseover->mask ^= road;
				else
					b.Cycle();
					//b.Activate(b.mouseover->units.back());
			}
	}

	if (b.Active() && enabled.unitaction)
	{
		// int n = 0;
		for (auto&& a : b.Active()->ut->available)
		{
			a->ParseInput(e);
		}
	}
	if (enabled.minimap) mm.ParseInput(e);
	return false;
}

void C35::MapGui::Update(int ms)
{
	if (enabled.minimap) mm.Update(ms);
	auto& b = board;
	if (b.Active() && enabled.unitaction)
		for (auto&& a : b.Active()->ut->available)
			a->Update(ms);
}

bool C35::MapGui::Done() const
{
	return false;
}
