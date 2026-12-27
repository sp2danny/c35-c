
#include <iostream>
#include <fstream>
#include <chrono>
#include <cassert>

#include <alib.hpp>

#include "FrameForwards.h"

#include "Hexagon.h"
#include "Board.h"
#include "Unit.h"
#include "Player.h"
#include "MapGui.h"
#include "GamePlay.h"
#include "DLog.h"

namespace C35
{
class MainFrame : public Frame
{
public:
	MainFrame();
	~MainFrame();

	virtual void Display(sf::RenderWindow&) override;
	virtual bool Done() override;
	virtual void Update(int) override;
	virtual bool ParseInput(sf::Event&) override;

private:
	bool wantsQuit = false;

	Ref<Player> p1, p2;

	MapGui gui;

	typedef std::chrono::time_point<std::chrono::high_resolution_clock> TP;

	TP t1, t2, t3;

	float dx = 0, dy = 0;
	float iox, ioy;
	float fps = 15.0f, old_fps = 15.0f;

	sf::Font   font;
	sf::Text   text;

	GamePlay game;

	int mx, my;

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
	: text(font)
{
	t1 = t2 = t3 = std::chrono::high_resolution_clock::now();

	Board& board = Game();

	board.Randomize(75, 55);
	board.Instance();

	MakeActions();
	MakeUnits();

	bool ok = font.openFromFile("arial.ttf");
	if (ok)
		text = sf::Text(font, " ");

	int p1c, p2c;
	while (true) {
		p1c = rand() % 256;
		p2c = rand() % 256;
		if (round_diff(p1c, p2c, 256) > 25) break;
	}

	p1         = Player::lookup(Player::create(p1c, board, true))->ref();
	p1->name() = "Player One";
	p2         = Player::lookup(Player::create(p2c, board, true))->ref();
	p2->name() = "Player Two";

	Ref<Unit> u;

	u = board.Spawn("Settler", p1, {7, 7});
	board.Activate(u);
	auto hx = u->at;
	iox = hx->px - WW / 2.0f;
	ioy = hx->py - HH / 2.0f;
	Game().ox = (int)iox;
	Game().oy = (int)ioy;
	u = board.Spawn("Worker",  p2, {8, 7});
	u->set("mine", Degree[Dir6::d6_right]);
	u->currently.action = UnitAction::working;
	u->currently.facing = Dir6::d6_right;
	u = board.Spawn("Worker",  p2, {8, 8});
	u->set("road", 270);
	Game().Activate(u);
	u = board.Spawn("Warrior", p2, {9, 7});
	u->set("attack");
	u = board.Spawn("Horseman", p1, {9, 8});
	u->set("idle");
	u = board.Spawn("Pikeman", p2, {9, 9});
	u->set("fortify");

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
}

void MainFrame::Display(sf::RenderWindow& rw)
{
	Game().Display(rw);
	gui.Display(rw);

	auto dur = std::chrono::duration_cast<std::chrono::microseconds>(t3 - t2).count();
	fps = 1'000'000.0f / (float)dur;
	old_fps  = 0.99f * old_fps + 0.01f * fps;

	auto fps_s = std::to_string((int)(old_fps + 0.5f));
	fps_s += " (" + std::to_string((int)iox);
	fps_s += "," + std::to_string((int)ioy) + ")";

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

bool MainFrame::Done()
{
	return wantsQuit;
}

void MainFrame::Update(int ms)
{
	Game().Update(ms);
	gui.Update(ms);
	t1 = t2;
	t2 = t3;
	t3 = std::chrono::high_resolution_clock::now();
	iox += dx * (ms/1000.0f);
	ioy += dy * (ms/1000.0f);
	Game().ox = (int)iox;
	Game().oy = (int)ioy;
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
	if (!ate) game.parseInput(e);

	auto& b = Game();
	if (b.ox != (int)iox) iox = (float)b.ox;
	if (b.oy != (int)ioy) ioy = (float)b.oy;

	return false;
}

FramePtr MakeMainFrame()
{
	return std::make_shared<MainFrame>();
}

}  // namespace C35
