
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


float angles[6];
constexpr float pi2 = 2 * 3.1415926536;

C35::MapGui::~MapGui() = default;

void C35::MapGui::Init()
{
	Atlas atl;

	atl.LoadJson("img/atlas.json");
	atl.LoadAtlas("img/atlas.png");

	moveBox.dirs[ d6_upright   ].Load( "img/btn_ur.png" );
	moveBox.dirs[ d6_right     ].Load( "img/btn_r.png"  );
	moveBox.dirs[ d6_downright ].Load( "img/btn_dr.png" );
	moveBox.dirs[ d6_downleft  ].Load( "img/btn_dl.png" );
	moveBox.dirs[ d6_left      ].Load( "img/btn_l.png"  );
	moveBox.dirs[ d6_upleft    ].Load( "img/btn_ul.png" );

	// gui->moveBox.dirs[d6_right].LoadImage( atl.Get("movement/e") );

	moveBox.bsz = 56;

	float a = 60 * pi2 / 360.0;
	for (Dir6 d=d6_beg; d<d6_end; ++d)
	{
		angles[d] = a;
		a -= 60 * pi2 / 360.0;
		if (a<0) a += pi2;
	}

	moveBox.cl.x = WW * 0.50;
	moveBox.cl.y = HH * 0.80;

	for (Dir6 d = Dir6::d6_beg; d != d6_end; ++d)
	{
		float a = angles[d];
		moveBox.bp[d].x = moveBox.cl.x + 45.0f * std::cos(a);
		moveBox.bp[d].y = moveBox.cl.y - 45.0f * std::sin(a);
	}

	(void)font.openFromFile("arial.ttf");
	text = std::make_unique<sf::Text>(font, " ");
	box.LoadBMP("img/uib.bmp", {255, 0, 255}, 0, 0);
	box.Instance(0);
	boxr = box.Refl(0);
	bw   = box.Width();
	bh   = box.Height();
	boxr.setPosition({(float)WW - bw, (float)HH - bh});

	#ifndef NDEBUG

	dbg_box = box.Refl(0);
	dbg_box.setPosition({(float)WW - bw, (float)HH - 2*bh});

	#endif

	box.UnloadBase();

	circ.LoadBMP("img/circ_g.bmp", {255, 0, 255}, {0,255,0}, 33, 21);
	//circ.LoadBMP("img/circ_g.bmp", {255, 0, 255}, 33, 21);
	circr = circ.Refl(0);

	show.minimap = enabled.minimap = true;
	show.unitaction = enabled.unitaction = true;
}

void C35::MapGui::atTurn(Ref<Player> p)
{
	pat = p;
	UC col = p->color;
	circ.Instance(col);
	circr = circ.Refl(col);
}

void C35::MapGui::Display(sf::RenderWindow& rw)
{
	rw.draw(boxr);

	float HH = rw.getSize().y;
	float WW = rw.getSize().x;

	if (gameplay.Selected())
	{

		Unit& u = *gameplay.Selected();

		if (u.canMove()) {

			for (Dir6 d = Dir6::d6_beg; d != d6_end; ++d)
			{
				auto r = moveBox.dirs[d].Refl(0);
				r.setPosition(moveBox.bp[d]);

				if (moveBox.hl[d]) // highlight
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

		text->setString(u.name());
		text->setCharacterSize(18);
		text->setStyle(sf::Text::Bold);
		text->setFillColor(sf::Color::Black);
		auto bnds = text->getLocalBounds();
		int  tw   = (int)bnds.size.x;

		text->setPosition({WW - bw + bw / 2.0f - tw / 2.0f, HH - bh + 12.0f});
		rw.draw(*text);

		std::string stats = std::to_string(u.stats.a)  + "." + std::to_string(u.stats.d) + " "
		                  + std::to_string(u.stats.hr) + "/" + std::to_string(u.stats.h) + " "
		                  + std::to_string(u.stats.mr) + "/" + std::to_string(u.stats.m);

		text->setString(stats);
		text->setCharacterSize(14);
		text->setStyle(0);
		text->setFillColor(sf::Color::Black);
		bnds = text->getLocalBounds();
		tw   = (int)bnds.size.x;

		text->setPosition({WW - bw + bw / 2.0f - tw / 2.0f, HH - bh + 30.0f});
		rw.draw(*text);

		#ifndef NDEBUG

		rw.draw(dbg_box);

		auto tail = Log::Tail(Log::sInfo /*Debug*/, 6);

		int i = 0;
		int xx = WW - bw + 36;
		int yy = HH - 2*bh + 14;
		int dy = bh / 8;
		for (auto s : tail)
		{

			text->setString(s);
			text->setCharacterSize(14);
			text->setStyle(0);
			text->setFillColor(sf::Color::Black);

			text->setPosition({(float)xx, (float)yy + i++*dy});

			rw.draw(*text);

		}

		#endif

		auto hex = gameplay.Selected()->at;
		if (hex)
		{
			sf::Vector2f pos((float)hex->px - board.ox, (float)hex->py - board.oy);
			circr.setPosition(pos);
			rw.draw(circr);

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

		float hz = moveBox.bsz / 2;

		for (Dir6 d = d6_beg; d != d6_end; ++d)
		{
			auto px = moveBox.bp[d].x + hz;
			auto py = moveBox.bp[d].y + hz;

			auto dst = std::hypot( my-py , mx-px );

			if (dst<0.8f*hz) {
				moveBox.hl[d] = true;
				b.mouseover = nullptr;
				consumed = true;
			} else
				moveBox.hl[d] = false;
		}
	}

	if (const auto* mousePressed = e.getIf<sf::Event::MouseButtonPressed>())
	{
		Dir6 kd = d6_end;

		mx = mousePressed->position.x;
		my = mousePressed->position.y;

		float hz = moveBox.bsz / 2;

		for (Dir6 d = d6_beg; d != d6_end; ++d)
		{
			auto px = moveBox.bp[d].x + hz;
			auto py = moveBox.bp[d].y + hz;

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

			GameEngine{}.Execute(fc);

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
