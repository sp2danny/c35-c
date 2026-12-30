
#include "pch.hpp"

#include <cassert>

#include <alib.hpp>

#include "FrameForwards.h"

#include "Hexagon.h"
#include "Board.h"
#include "Unit.h"
#include "Player.h"
#include "MapGui.h"
#include "GamePlay.h"
#include "Conductor.h"
#include "GameEngine.h"
#include "DLog.h"

namespace C35
{
class MainFrame : public Frame
{
public:
	MainFrame();
	~MainFrame();

	virtual void Display(sf::RenderWindow&) override;
	virtual bool Done() const override;
	virtual void Update(int) override;
	virtual bool ParseInput(sf::Event&) override;

private:
	bool wantsQuit = false;

	Ref<Player> p1, p2, p3;

	GamePlay gameplay{board};
	GameEngine engine;
	Conductor conductor;
	MapGui gui{gameplay};

	typedef std::chrono::time_point<std::chrono::high_resolution_clock> TP;

	TP t1, t2, t3;

	float dx = 0, dy = 0;
	float iox, ioy;
	float fps = 15.0f, old_fps = 15.0f;

	sf::Font   font;
	sf::Text   text;

	//GamePlay game;

	int mx, my;

	alib::CIS pld;

	alib::CIS d1, d2, d3;

};

int round_diff(int a, int b, int max)
{
	int m, min = max;

	m = abs( a - b );      if (m < min) min = m;
	m = abs( a + max - b); if (m < min) min = m;
	m = abs( b + max - a); if (m < min) min = m;

	return min;
}

MainFrame::MainFrame()
	:
		engine(board),
		text(font)
{

	alib::CIS pld;
	pld.Load("img/pdot.cis");

	t1 = t2 = t3 = std::chrono::high_resolution_clock::now();

	board.Clear();
	Ref<Unit>::Clear();
	Ref<HexCore>::Clear();

	board.Randomize(75, 55);
	board.Instance();

	MakeActions();
	MakeUnits();

	bool ok = font.openFromFile("arial.ttf");
	if (ok)
		text = sf::Text(font, " ");

	int p1c, p2c, p3c;
	while (true) {
		p1c = rand() % 256;
		p2c = rand() % 256;
		p3c = rand() % 256;
		if (round_diff(p1c, p2c, 256) < 20) continue;
		if (round_diff(p1c, p3c, 256) < 20) continue;
		if (round_diff(p2c, p3c, 256) < 20) continue;
		break;
	}

	p1         = Player::lookup(Player::create(p1c, board, true))->ref();
	p1->name() = "Player One";
	p2         = Player::lookup(Player::create(p2c, board, true))->ref();
	p2->name() = "Player Two";
	p3         = Player::lookup(Player::create(p3c, board, true))->ref();
	p3->name() = "Player Three";

	gameplay.pak = p2;
	gui.atTurn(p2);

	/*
	[[maybe_unused]]
	auto ra = [](C35::Player& p) {
		switch (rand()%3)
		{
			case 0:
				p.ha = -180;
				break;
			case 1:
				p.ha = +80;
				break;
			default:
				break;
		}
	};

	ra(*p1); ra(*p2);
	*/

	d1 = pld;
	//d1.Adjust(p1->ha);
	d1.Instance(p1->color);

	d2 = pld;
	//d2.Adjust(p2->ha);
	d2.Instance(p2->color);

	d3 = pld;
	//d3.Adjust(p3->ha);
	d3.Instance(p3->color);

	Ref<Unit> u;

	u = board.Spawn("Settler", p1, {7, 7});
	auto hx = u->at;
	iox = hx->px - WW / 2.0f;
	ioy = hx->py - HH / 2.0f;
	board.ox = (int)iox;
	board.oy = (int)ioy;
	u = board.Spawn("Worker",  p2, {8, 7});
	u->set("mine", Degree[Dir6::d6_right]);
	u->currently.action = UnitAction::working;
	u->currently.facing = Dir6::d6_right;
	u = board.Spawn("Worker",  p2, {8, 8});
	u->set("road", 270);
	gameplay.Select(u);
	u = board.Spawn("Pikeman", p1, {9, 7});
	u->set("fortify");
	u = board.Spawn("Warrior", p1, {10, 7});
	u->set("fortify");
	u = board.Spawn("Horseman", p2, {9, 8});
	u->set("idle");
	u = board.Spawn("Pikeman", p2, {9, 8});
	u->set("idle");

	Unit::unloadBase();

	gui.Recalc();
}

MainFrame::~MainFrame()
{
	UnitType::clear();
	Unit::clear();
	Unit::clearcache();
	Player::clear();
	Action::clear();
	Log::Message(Log::sInfo, "MainFrame shutting down");
}

void MainFrame::Display(sf::RenderWindow& rw)
{
	board.Display(rw, gameplay.Selected());
	gui.Display(rw);

	float HH = rw.getSize().y;
	[[maybe_unused]] float WW = rw.getSize().x;

	auto r1 = d1.Refl(p1->color);
	r1.setPosition({50,HH-50});
	r1.draw(rw, {});

	auto r2 = d2.Refl(p2->color);
	r2.setPosition({50,HH-100});
	r2.draw(rw, {});

	auto r3 = d3.Refl(p3->color);
	r3.setPosition({50,HH-150});
	r3.draw(rw, {});

	auto dur = std::chrono::duration_cast<std::chrono::microseconds>(t3 - t2).count();
	fps = 1'000'000.0f / (float)dur;
	old_fps  = 0.99f * old_fps + 0.01f * fps;

	auto fps_s = std::to_string((int)(old_fps + 0.5f));
	//fps_s += " (" + std::to_string((int)iox);
	//fps_s += "," + std::to_string((int)ioy) + ")  0x";
	//fps_s += std::to_string( (long long)board.mouseover );

	text.setString(fps_s);
	text.setCharacterSize(14);
	text.setStyle(0);
	text.setFillColor(sf::Color::Black);
	text.setPosition({5, 5});
	rw.draw(text);
	text.setFillColor(sf::Color::White);
	text.setPosition({4, 4});
	rw.draw(text);

	rw.setTitle(fps_s);
}

bool MainFrame::Done() const
{
	return wantsQuit;
}

void MainFrame::Update(int ms)
{
	conductor.Update(ms);
	board.Update(ms);
	gui.Update(ms);
	t1 = t2;
	t2 = t3;
	t3 = std::chrono::high_resolution_clock::now();
	iox += dx * (ms/1000.0f);
	ioy += dy * (ms/1000.0f);
	board.ox = (int)iox;
	board.oy = (int)ioy;
}

bool MainFrame::ParseInput(sf::Event& e)
{
	static struct
	{
		bool dn, up, lf, rg;
	} down = {0, 0, 0, 0};

	if (const auto* keyPressed = e.getIf<sf::Event::KeyPressed>())    
	{
		if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) wantsQuit = true;

		if (keyPressed->scancode == sf::Keyboard::Scancode::Left)  down.lf = true;
		if (keyPressed->scancode == sf::Keyboard::Scancode::Right) down.rg = true;
		if (keyPressed->scancode == sf::Keyboard::Scancode::Up)    down.up = true;
		if (keyPressed->scancode == sf::Keyboard::Scancode::Down)  down.dn = true;
	}

	if (const auto* keyReleased = e.getIf<sf::Event::KeyReleased>())    
	{
		if (keyReleased->scancode == sf::Keyboard::Scancode::Left)  down.lf = false;
		if (keyReleased->scancode == sf::Keyboard::Scancode::Right) down.rg = false;
		if (keyReleased->scancode == sf::Keyboard::Scancode::Up)    down.up = false;
		if (keyReleased->scancode == sf::Keyboard::Scancode::Down)  down.dn = false;
	}

	if (const auto* mousePressed = e.getIf<sf::Event::MouseButtonPressed>())
	{
		mx = mousePressed->position.x;
		my = mousePressed->position.y;
		C35::Log::Message(C35::Log::sDebug, "clicked at " + std::to_string(mx) + "," + std::to_string(my));
	}

	float s = 350.0f;
	dx = dy = 0;
	if (down.dn) dy += s;
	if (down.up) dy -= s;
	if (down.rg) dx += s;
	if (down.lf) dx -= s;

	bool ate = gui.ParseInput(e);
	if (!ate && !conductor.Busy()) ate = gameplay.ParseInput(e);

	auto& b = board;
	if (b.ox != (int)iox) iox = (float)b.ox;
	if (b.oy != (int)ioy) ioy = (float)b.oy;

	return ate;
}

FramePtr MakeMainFrame()
{
	return std::make_shared<MainFrame>();
}

}  // namespace C35
