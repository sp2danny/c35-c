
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

struct C35::MapView::Data
{
	Data() : text(font) {}

	sf::Font   font;
	sf::Text   text;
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

	Panel pbox;

	Atlas atlas;

	Button endTurn;

	Sound sound;

};

C35::MapView::MapView() = default;
C35::MapView::~MapView() = default;

static float angles[6];
constexpr float pi2 = 2 * 3.1415926536;

void C35::MapView::Init()
{
	data = std::make_unique<Data>();

	data->sound.Load("snd/press.mp3");

	data->atlas.LoadJson("img/gui/atlas.json");
	data->atlas.LoadAtlas("img/gui/atlas.png");

	data->moveBox.dirs[ d6_upright   ].Load( "img/gui/btn_ur.png" );
	data->moveBox.dirs[ d6_right     ].Load( "img/gui/btn_r.png"  );
	data->moveBox.dirs[ d6_downright ].Load( "img/gui/btn_dr.png" );
	data->moveBox.dirs[ d6_downleft  ].Load( "img/gui/btn_dl.png" );
	data->moveBox.dirs[ d6_left      ].Load( "img/gui/btn_l.png"  );
	data->moveBox.dirs[ d6_upleft    ].Load( "img/gui/btn_ul.png" );

	// gui->moveBox.dirs[d6_right].LoadImage( atl.Get("movement/e") );

	data->endTurn.Create(data->atlas, "round", "icons/skip", 45, 40, 0.25f);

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

	for (Dir6 d = Dir6::d6_beg; d != d6_end; ++d)
	{
		float a = angles[d];
		data->moveBox.bp[d].x = data->moveBox.cl.x + 45.0f * std::cos(a);
		data->moveBox.bp[d].y = data->moveBox.cl.y - 45.0f * std::sin(a);
	}

	bool ok = data->font.openFromFile("img/cinzel.ttf");
	if (ok)
		data->text = sf::Text{data->font, " "};

	data->box.LoadBMP("img/gui/uib.bmp", {255, 0, 255}, 0, 0);
	data->box.Instance(0);
	data->boxr = data->box.Refl(0);
	data->bw   = data->box.Width();
	data->bh   = data->box.Height();
	data->boxr.setPosition({(float)WW - data->bw, (float)HH - data->bh});


	data->pbox.Create(data->atlas, "panels/decorative", data->bw, data->bh);
	data->pbox.Position() = {WW - data->bw, HH - data->bh};

	data->endTurn.SetPosition(WW - data->bw + 15, HH - data->bh + 15);

	#ifndef NDEBUG

	data->dbg_box = data->box.Refl(0);
	data->dbg_box.setPosition({(float)WW - data->bw, (float)HH - 2*data->bh});

	#endif

	data->box.UnloadBase();

	data->circ.LoadBMP("img/gui/circ_g.bmp", {255, 0, 255}, {0,255,0}, 33, 21);
	data->circr = data->circ.Refl(0);

}

void C35::MapView::Clear()
{
	data.reset();
}

void C35::MapView::Display(sf::RenderWindow& rw)
{
	if (!data) return;

	data->pbox.Display(rw);

	//rw.draw(data->boxr);

	float HH = rw.getSize().y;
	float WW = rw.getSize().x;

	bool cb = conductor.Buisy();

	if (selected)
	{

		Unit& u = *selected;

		if (u.canMove() && !cb) {

			for (Dir6 d = Dir6::d6_beg; d != d6_end; ++d)
			{
				auto r = data->moveBox.dirs[d].Refl(0);
				r.setPosition(data->moveBox.bp[d]);

				if (data->moveBox.hl[d]) // highlight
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

		data->text.setString(u.name());
		data->text.setCharacterSize(18);
		data->text.setStyle(sf::Text::Bold);
		data->text.setFillColor(sf::Color::Black);
		auto bnds = data->text.getLocalBounds();
		int  tw   = (int)bnds.size.x;

		data->text.setPosition({WW - data->bw + data->bw / 2.0f - tw / 2.0f, HH - data->bh + 12.0f});
		rw.draw(data->text);

		std::string stats = std::to_string(u.stats.a)  + "." + std::to_string(u.stats.d) + " "
		                  + std::to_string(u.stats.hr) + "/" + std::to_string(u.stats.h) + " "
		                  + std::to_string(u.stats.mr) + "/" + std::to_string(u.stats.m);

		data->text.setString(stats);
		data->text.setCharacterSize(14);
		data->text.setStyle(0);
		data->text.setFillColor(sf::Color::Black);
		bnds = data->text.getLocalBounds();
		tw   = (int)bnds.size.x;

		data->text.setPosition({WW - data->bw + data->bw / 2.0f - tw / 2.0f, HH - data->bh + 30.0f});
		rw.draw(data->text);

		#ifndef NDEBUG

		rw.draw(data->dbg_box);

		auto tail = Log::Tail(Log::sInfo /*Debug*/, 6);

		int i = 0;
		int xx = WW - data->bw + 36;
		int yy = HH - 2*data->bh + 14;
		int dy = data->bh / 8;
		for (auto s : tail)
		{

			data->text.setString(s);
			data->text.setCharacterSize(14);
			data->text.setStyle(0);
			data->text.setFillColor(sf::Color::Black);
			data->text.setPosition({(float)xx, (float)yy + i++*dy});

			rw.draw(data->text);

		}

		#endif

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

		// int n = 0;
		/*for (auto&& a : actionGroupUnit)
		{
			if (show.unitaction && a->enabled && a->visible) rw.draw(a->refl);
			// auto r = a->button.Refl(0, 0);
			// r.setPosition((float)a->x, (float)a->y);
			// rw.draw(r);
		}*/
	}

	data->endTurn.Display(rw);


}

void C35::MapView::Update(int ms)
{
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
			if (data)
				data->circr = data->circ.Refl(col);
		}
	}

	data->endTurn.Enabled(!conductor.Buisy());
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

	int mx, my;

	const auto* mouseMoved = e.getIf<sf::Event::MouseMoved>();
	const auto* mousePressed = e.getIf<sf::Event::MouseButtonPressed>();

	bool cb = conductor.Buisy();

	auto res = data->endTurn.ParseInputAlt(e);

	if (res.clicked)
	{
		engine.Execute( EndTurnCommand{players.atTurn} );
		return true;
	}

	consumed |= res.ate;

	if (mouseMoved && !cb)
	{
		mx = mouseMoved->position.x;
		my = mouseMoved->position.y;

		auto hx     = b.Pix(mx + b.ox, my + b.oy);
		b.mouseover = hx;

		float hz = data->moveBox.bsz / 2;

		for (Dir6 d = d6_beg; d != d6_end; ++d)
		{
			auto px = data->moveBox.bp[d].x + hz;
			auto py = data->moveBox.bp[d].y + hz;

			auto dst = std::hypot( my-py , mx-px );

			if (dst<0.8f*hz) {
				data->moveBox.hl[d] = true;
				b.mouseover = nullptr;
				consumed = true;
			} else
				data->moveBox.hl[d] = false;
		}
	}

	if (mousePressed && !cb)
	{
		Dir6 kd = d6_end;

		mx = mousePressed->position.x;
		my = mousePressed->position.y;

		float hz = data->moveBox.bsz / 2;

		for (Dir6 d = d6_beg; d != d6_end; ++d)
		{
			auto px = data->moveBox.bp[d].x + hz;
			auto py = data->moveBox.bp[d].y + hz;

			auto dst = std::hypot( my-py , mx-px );

			if (dst<0.8f*hz) {
				kd = d;
				break;
			}
		}

		auto u = selected;

		if (u && kd < d6_end)
		{
			data->sound.Play("snd/press.mp3");


			FlexCommand fc{u, kd};

			Log::Message(Log::sInfo, "issued flex command");

			engine.Execute(fc);

			consumed = true;
		}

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

    /*
    if (const auto* click = e.getIf<sf::Event::MouseButtonPressed>()) {
        if (click->position.x >= WW - gui->bw && click->position.y >= HH - gui->bh) return true;
    }
    */

    return consumed;

}

