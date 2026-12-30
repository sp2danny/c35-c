
#include "pch.hpp"

#include "MapGui.h"

#include <alib.hpp>

#include "Common.h"
#include "Unit.h"
#include "Hexagon.h"
#include "Minimap.h"
#include "Board.h"
#include "DLog.h"
#include "Command.h"
#include "GameEngine.h"

#include "Atlas.h"

struct C35::MapGui::Data
{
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

float angles[6];
constexpr float pi2 = 2 * 3.1415926536;

C35::MapGui::~MapGui() = default;

C35::MapGui::MapGui(GamePlay& gameplay) : gameplay(gameplay), mm(25, 25)
{
	gui = std::make_unique<Data>();

	Atlas atl;

	atl.LoadJson("img/atlas.json");
	atl.LoadAtlas("img/atlas.png");

	gui->moveBox.dirs[ d6_upright   ].Load( "img/btn_ur.png" );
	gui->moveBox.dirs[ d6_right     ].Load( "img/btn_r.png"  );
	gui->moveBox.dirs[ d6_downright ].Load( "img/btn_dr.png" );
	gui->moveBox.dirs[ d6_downleft  ].Load( "img/btn_dl.png" );
	gui->moveBox.dirs[ d6_left      ].Load( "img/btn_l.png"  );
	gui->moveBox.dirs[ d6_upleft    ].Load( "img/btn_ul.png" );

	// gui->moveBox.dirs[d6_right].LoadImage( atl.Get("movement/e") );

	gui->moveBox.bsz = 56;

	float a = 60 * pi2 / 360.0;
	for (Dir6 d=d6_beg; d<d6_end; ++d)
	{
		angles[d] = a;
		a -= 60 * pi2 / 360.0;
		if (a<0) a += pi2;
	}

	gui->moveBox.cl.x = WW * 0.50;
	gui->moveBox.cl.y = HH * 0.80;

	for (Dir6 d = Dir6::d6_beg; d != d6_end; ++d)
	{
		float a = angles[d];
		gui->moveBox.bp[d].x = gui->moveBox.cl.x + 45.0f * std::cos(a);
		gui->moveBox.bp[d].y = gui->moveBox.cl.y - 45.0f * std::sin(a);
	}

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

	gui->circ.LoadBMP("img/circ_g.bmp", {255, 0, 255}, {0,255,0}, 33, 21);
	//gui->circ.LoadBMP("img/circ_g.bmp", {255, 0, 255}, 33, 21);
	gui->circr = gui->circ.Refl(0);

	show.minimap = enabled.minimap = true;
	show.unitaction = enabled.unitaction = true;
}

void C35::MapGui::atTurn(Ref<Player> p)
{
	pat = p;
	UC col = p->color;
	gui->circ.Instance(col);
	gui->circr = gui->circ.Refl(col);
}

void C35::MapGui::Display(sf::RenderWindow& rw)
{
	rw.draw(gui->boxr);

	float HH = rw.getSize().y;
	float WW = rw.getSize().x;

	if (gameplay.Selected())
	{

		Unit& u = *gameplay.Selected();

		if (u.canMove()) {

			for (Dir6 d = Dir6::d6_beg; d != d6_end; ++d)
			{
				auto r = gui->moveBox.dirs[d].Refl(0);
				r.setPosition(gui->moveBox.bp[d]);

				if (gui->moveBox.hl[d]) // highlight
				{
					rw.draw(r);
					rw.draw(r, sf::BlendAdd);
				}
				else
				{
					rw.draw(r);
				}
			}
		}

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

		auto hex = gameplay.Selected()->at;
		if (hex)
		{
			sf::Vector2f pos((float)hex->px - board.ox, (float)hex->py - board.oy);
			gui->circr.setPosition(pos);
			rw.draw(gui->circr);

			auto r = gameplay.Selected()->refl;
			r.setPosition(pos);
			rw.draw(r);
		}

		// int n = 0;
		for (auto&& a : actionGroupUnit)
		{
			if (show.unitaction && a->enabled && a->visible) rw.draw(a->refl);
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
	bool consumed = false;

	if (const auto* mouseMoved = e.getIf<sf::Event::MouseMoved>())
	{
		mx = mouseMoved->position.x;
		my = mouseMoved->position.y;

		auto hx     = b.Pix(mx + b.ox, my + b.oy);
		b.mouseover = hx;

		float hz = gui->moveBox.bsz / 2;

		for (Dir6 d = d6_beg; d != d6_end; ++d)
		{
			auto px = gui->moveBox.bp[d].x + hz;
			auto py = gui->moveBox.bp[d].y + hz;

			auto dst = std::hypot( my-py , mx-px );

			if (dst<0.8f*hz) {
				gui->moveBox.hl[d] = true;
				b.mouseover = nullptr;
				consumed = true;
			} else
				gui->moveBox.hl[d] = false;
		}
	}

	if (const auto* mousePressed = e.getIf<sf::Event::MouseButtonPressed>())
	{
		Dir6 kd = d6_end;

		mx = mousePressed->position.x;
		my = mousePressed->position.y;

		float hz = gui->moveBox.bsz / 2;

		for (Dir6 d = d6_beg; d != d6_end; ++d)
		{
			auto px = gui->moveBox.bp[d].x + hz;
			auto py = gui->moveBox.bp[d].y + hz;

			auto dst = std::hypot( my-py , mx-px );

			if (dst<0.8f*hz) {
				kd = d;
				break;
			}
		}

		auto u = gameplay.selected;

		if (u && kd < d6_end)
		{
			[[maybe_unused]]
			FlexCommand fc{u, kd};
			// process;
			Log::Message(Log::sInfo, "issued flex command");

			GameEngine{board}.Execute(fc);

			consumed = true;
		}

	}

    SyncActions();

    if (!consumed && gameplay.Selected() && enabled.unitaction && show.unitaction) {
        for (auto a : actionGroupUnit)
        	if (a && a->ParseInput(e))
        		consumed = true;
    }

    if (!consumed && enabled.minimap && show.minimap && mm.ParseInput(e))
    	consumed = true;

    /*
    if (const auto* click = e.getIf<sf::Event::MouseButtonPressed>()) {
        if (click->position.x >= WW - gui->bw && click->position.y >= HH - gui->bh) return true;
    }
    */

    return consumed;
}

void C35::MapGui::SyncActions()
{
    auto selected = gameplay.Selected();
    if (selected == lastSelection) return;
    lastSelection = selected;
    Action::AllOff();
    actionGroupUnit.clear();
    if (!selected) return;
    for (auto type : selected->ut->available) {
        auto* button = Action::lookup(Action::lookup(ActionName(type)));
        if (button) actionGroupUnit.push_back(button->ref());
    }
    int i = 0, n = static_cast<int>(actionGroupUnit.size());
    for (auto a : actionGroupUnit) {
        a->x = WW / 2 - 25 * n + 50 * i++;
        a->y = HH - 20;
        a->enabled = a->visible = true;
        a->Update(0);
    }
}

void C35::MapGui::Update(int ms)
{
    auto sel = gameplay.Selected();
	if (sel)
		if (sel->dead || !sel->canMove()) 
			gameplay.Select({});

	if (enabled.minimap) mm.Update(ms);
	SyncActions();
	if (sel && enabled.unitaction)
		for (auto&& a : actionGroupUnit)
			a->Update(ms);
}

bool C35::MapGui::Done() const
{
	return false;
}
