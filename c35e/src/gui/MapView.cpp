
#include "pch.hpp"

#include "MapView.h"

#include "DLog.h"
#include "Board.h"
#include "Command.h"
#include "GameEngine.h"
#include "Conductor.h"
#include "Button.h"
#include "Atlas.h"
#include "Common.h"
#include "Panel.h"
#include "Sound.h"
#include "Forwards.h"
#include "Panel.h"

struct C35::MapView::Data
{
	Data() : text(font) {}

	sf::Font   font;
	sf::Text   text;
	alib::CIS  box;
	alib::BA   circ;
	alib::Refl boxr, circr;
	//alib::Refl dbg_box;
	int        bw, bh;

	struct MoveBox {

		Button dirBtns[6];
		sf::Vector2f cl;
		sf::Vector2f bp[6];
		bool hl[6] = {0};
		float bsz;

	} moveBox;

	Panel pbox;

	Atlas atlas;

	Atlas atl2;

	Button endTurn;
	Button wake;

	Sound sound;

	sf::Image movement[4];

	sf::Image health_back;
	sf::Image health_dot_r;
	sf::Image health_dot_g;
	sf::Image health_dot_e;

	NineSlice healt_back_9;

};

C35::MapView::MapView() = default;
C35::MapView::~MapView() = default;

static float angles[6];
constexpr float pi2 = 2 * 3.1415926536;

void C35::MapView::Init()
{
	data = std::make_unique<Data>();

	data->sound.Load("snd/press.mp3");

	data->atlas.LoadAtlas("img/gui/atlas.json", "img/gui/atlas.png");

	data->atlas.LoadAtlas("img/gui/atlas/btn.json",       "img/gui/atlas/btn.png");
	data->atlas.LoadAtlas("img/gui/atlas/arrow.json",     "img/gui/atlas/arrow.png");
	data->atlas.LoadAtlas("img/gui/atlas/actions.json",   "img/gui/atlas/actions.png");
	data->atlas.LoadAtlas("img/gui/atlas/next_turn.json", "img/gui/atlas/next_turn.png");
	data->atlas.LoadAtlas("img/gui/atlas/panel.json",     "img/gui/atlas/panel.png");
	data->atlas.LoadAtlas("img/gui/atlas/status.json",    "img/gui/atlas/status.png");

	data->moveBox.dirBtns[ d6_upright   ].Create(data->atlas, "round", "movement/ne", 44, 44, 1.f);
	data->moveBox.dirBtns[ d6_right     ].Create(data->atlas, "round", "movement/e",  44, 44, 1.f);
	data->moveBox.dirBtns[ d6_downright ].Create(data->atlas, "round", "movement/se", 44, 44, 1.f);
	data->moveBox.dirBtns[ d6_downleft  ].Create(data->atlas, "round", "movement/sw", 44, 44, 1.f);
	data->moveBox.dirBtns[ d6_left      ].Create(data->atlas, "round", "movement/w",  44, 44, 1.f);
	data->moveBox.dirBtns[ d6_upleft    ].Create(data->atlas, "round", "movement/nw", 44, 44, 1.f);

	data->movement[0] = data->atlas.Get("status/movement_0");
	data->movement[1] = data->atlas.Get("status/movement_1");
	data->movement[2] = data->atlas.Get("status/movement_2");
	data->movement[3] = data->atlas.Get("status/movement_3");

	data->health_back   = data->atlas.Get("status/health_frame");
	data->health_dot_r  = data->atlas.Get("status/health_red");
	data->health_dot_g  = data->atlas.Get("status/health_green");
	data->health_dot_e  = data->atlas.Get("status/health_empty");

	data->healt_back_9.LoadImage(data->health_back);
	data->healt_back_9.SetSlice(data->atlas.GetSlice("status/health_frame"));

	data->endTurn.Create(data->atlas, "round", "actions/next_turn", 66, 66, 1.f);
	data->wake.Create(data->atlas, "round", "actions/wake", 44, 44, 1.f);

	data->moveBox.bsz = 56;

	float a = 60 * pi2 / 360.0;
	for (Dir6 d=d6_beg; d<d6_end; ++d)
	{
		angles[d] = a;
		a -= 60 * pi2 / 360.0;
		if (a<0) a += pi2;
	}

	data->moveBox.cl.x = WW * 0.50;
	data->moveBox.cl.y = HH * 0.80;

	data->wake.SetPosition(data->moveBox.cl.x, data->moveBox.cl.y);

	for (Dir6 d = Dir6::d6_beg; d != d6_end; ++d)
	{
		float a = angles[d];
		auto x = data->moveBox.bp[d].x = data->moveBox.cl.x + 45.0f * std::cos(a);
		auto y = data->moveBox.bp[d].y = data->moveBox.cl.y - 45.0f * std::sin(a);
		data->moveBox.dirBtns[d].SetPosition(x,y);
	}

	bool ok = data->font.openFromFile("img/cinzel.ttf");
	if (ok)
		data->text = sf::Text{data->font, " "};

	data->bw   = 290;
	data->bh   = 140;

	data->pbox.Create(data->atlas, "panels/decorative", data->bw, data->bh);
	data->pbox.Position() = {WW - data->bw, HH - data->bh};

	data->endTurn.SetPosition(WW - data->bw + 15, HH - data->bh + 15);

	data->box.UnloadBase();

	data->circ.Load("img/gui/unit_selected.ba");
	data->circr = data->circ.Refl(0);

}

void C35::MapView::Clear()
{
	data.reset();
}

void C35::MapView::Display(sf::RenderWindow& rw)
{
	if (!data) return;

	if (selected)
	{
		auto hex = selected->at;
		if (hex && !conductor.Buisy())
		{
			sf::Vector2f pos((float)hex->px - board.ox, (float)hex->py - board.oy);
			data->circr.setPosition(pos);
			rw.draw(data->circr);

			auto r = selected->refl;
			r.setPosition(pos);
			rw.draw(r);
		}
	}

	data->pbox.Position() = {WW - data->bw, HH - data->bh};
	data->pbox.Display(rw);

	#ifndef NDEBUG
	data->pbox.Position() = {WW - data->bw, HH - 2*data->bh - 25};
	data->pbox.Display(rw);
	#endif

	for (Dir6 d = Dir6::d6_beg; d != d6_end; ++d)
		data->moveBox.dirBtns[d].Display(rw);

	data->wake.Display(rw);

	if (selected)
	{
		Unit& u = *selected;

		data->text.setString(u.name());
		data->text.setCharacterSize(20);
		data->text.setStyle(sf::Text::Bold);
		data->text.setFillColor(antique_gold);
		data->text.setOutlineColor(charcoal);
		auto bnds = data->text.getLocalBounds();
		int  tw   = (int)bnds.size.x;

		data->text.setPosition({WW - data->bw + data->bw / 2.0f - tw / 2.0f, HH - data->bh + 14.0f});
		rw.draw(data->text);

		/*
		std::string stats = std::to_string(u.stats.a)  + "." + std::to_string(u.stats.d) + " "
		                  + std::to_string(u.stats.hr) + "/" + std::to_string(u.stats.h) + " "
		                  + std::to_string(u.stats.mr) + "/" + std::to_string(u.stats.m);

		data->text.setString(stats);
		data->text.setCharacterSize(16);
		data->text.setStyle(0);
		data->text.setFillColor(antique_gold);
		bnds = data->text.getLocalBounds();
		tw   = (int)bnds.size.x;

		data->text.setPosition({WW - data->bw + data->bw / 2.0f - tw / 2.0f, HH - data->bh + 35.0f});
		rw.draw(data->text);
		*/

		int mv_max = u.stats.m;
		int mv_rem = u.stats.mr;

		float x = WW - data->bw + data->bw/2 - 5.f;
		float y = HH - data->bh + 44.f;

		x -= 23.f * ((mv_max/3) + ((mv_max%3)?1:0));

		while (true)
		{
			if (mv_max <= 0) break;

			sf::Texture tex(sf::Vector2u(20, 20));

			if (mv_rem >= 3)
				tex.update(data->movement[3]);
			else if (mv_rem == 2)
				tex.update(data->movement[2]);
			else if (mv_rem == 1)
				tex.update(data->movement[1]);
			else if (mv_rem <= 0)
				tex.update(data->movement[0]);

			sf::Sprite spr(tex);
			spr.setPosition({x,y});
			rw.draw(spr);

			mv_rem -= 3;
			mv_max -= 3;
			x += 23.f;

		}

		{			
			int hp_cur = u.stats.hr;
			int hp_max = u.stats.h;

			x = WW - data->bw + data->bw/2 + 0.f;
			y = HH - data->bh + 46.f;

			{
				sf::RenderTexture s9 = data->healt_back_9.generate( 8 + hp_max*13 , 18);

				sf::Sprite spr{s9.getTexture()};
				spr.setPosition({x,y});
				rw.draw(spr);
			}

			sf::Texture tex(sf::Vector2u(12, 10));

			x += 5.f; y += 4.f;
			for (int i=0; i<hp_max; ++i)
			{
				if (i>hp_cur)
					tex.update(data->health_dot_e);
				else if (hp_cur <= 1)
					tex.update(data->health_dot_r);
				else
					tex.update(data->health_dot_g);

				sf::Sprite spr(tex);
				spr.setPosition({x,y});
				rw.draw(spr);
				x += 13.f;
			}
		}
	}

	#ifndef NDEBUG

	auto tail = Log::Tail(Log::sInfo /*Debug*/, 6);

	int i = 0;
	int xx = WW - data->bw + 36;
	int yy = HH - 2*data->bh - 10;
	int dy = data->bh / 8;
	for (auto s : tail)
	{

		data->text.setString(s);
		data->text.setCharacterSize(14);
		data->text.setStyle(0);
		data->text.setFillColor(antique_gold);
		data->text.setPosition({(float)xx, (float)yy + i++*dy});

		rw.draw(data->text);

	}

	#endif

	data->endTurn.Display(rw);
}

void C35::MapView::Update(int ms)
{
	bool cb = conductor.Buisy();

	if (selected)
	{
		if (selected->dead)
			selected = {};
	}

	if (selected)
	{
		auto p = selected->owner;
		if (p) {
			UC col = p->color;
			data->circr.ContinueWith(data->circ.Refl(col));
			data->circr.Update(ms*2/3);				
		}
	}

	for (Dir6 d = Dir6::d6_beg; d != d6_end; ++d)
	{
		data->moveBox.dirBtns[d].Enabled(selected && !cb && selected->canMove());
		data->moveBox.dirBtns[d].Update(ms);
	}

	data->wake.Enabled(selected && !cb && selected->canMove());

	data->endTurn.Enabled(!cb);
	data->endTurn.Update(ms);
}

void C35::MapView::Select(Ref<Unit> u)
{
	if (selected)
		selected->at->handled = false;

	selected = u;

	if (selected)
		selected->at->handled = true;
}


bool C35::MapView::ParseInput(sf::Event& e)
{
	auto& b = board;
	bool consumed = false;

	bool cb = conductor.Buisy();

	/* */
	for (Dir6 d = Dir6::d6_beg; d != d6_end; ++d)
	{
		auto res = data->moveBox.dirBtns[d].ParseInputAlt(e);
		consumed |= res.ate;
		if (res.clicked)
		{
			if (selected && !cb)
			{
				data->sound.Play("snd/press.mp3");
				FlexCommand fc{selected, d};
				Log::Message(Log::sInfo, "issued flex command");
				engine.Execute(fc);
				consumed = true;
			}
		}
		if (res.ate) {
			consumed = true;
			b.mouseover = nullptr;
		}

	}
	/* */

	[[maybe_unused]]
	int mx, my;

	[[maybe_unused]]
	const auto* mouseMoved = e.getIf<sf::Event::MouseMoved>();
	const auto* mousePressed = e.getIf<sf::Event::MouseButtonPressed>();

	data->wake.ParseInputAlt(e);

	auto res = data->endTurn.ParseInputAlt(e);

	if (res.clicked)
	{
		engine.Execute( EndTurnCommand{players.atTurn} );
		return true;
	}

	if (res.ate) {
		consumed = true;
		b.mouseover = nullptr;
	}

	while (!cb)
	{
		if (consumed) break;

		if (!mousePressed) break;

		auto* hex = board.Pix(mousePressed->position.x + board.ox, mousePressed->position.y + board.oy);
		if (!hex) break;

		if (mousePressed->button != sf::Mouse::Button::Left)
			break;

		if (hex->units.empty()) {
			Select({});
		} else {
			auto it = std::find(hex->units.begin(), hex->units.end(), selected);
			if (it == hex->units.end() || ++it == hex->units.end())
				it = hex->units.begin();

			if ( (*it)->owner != players.atTurn )
				Select({});
			else
				Select(*it);
		}
		consumed = true;
		break;
	}


	/*
    SyncActions();

    if (!consumed && gameplay.Selected() && enabled.unitaction && show.unitaction) {
        for (auto a : actionGroupUnit)
        	if (a && a->ParseInput(e))
        		consumed = true;
    }

    if (!consumed && enabled.minimap && show.minimap && mm.ParseInput(e))
    	consumed = true;
    */

    return consumed;

}

