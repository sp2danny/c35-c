
#include "pch.hpp"

#include <cassert>

#include <alib.hpp>

#include "FrameForwards.h"
#include "DLog.h"
#include "Board.h"
#include "Player.h"
#include "MapView.h"
#include "Conductor.h"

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

	typedef std::chrono::time_point<std::chrono::high_resolution_clock> TP;

	TP t1, t2, t3;

	float fps = 15.0f, old_fps = 15.0f;

	sf::Font   font;
	sf::Text   text;

	bool show_fps = true;

};

MainFrame::MainFrame()
	: text(font)
{

	t1 = t2 = t3 = std::chrono::high_resolution_clock::now();

	bool ok = font.openFromFile("img/arial.ttf");
	if (ok)
		text = sf::Text(font, " ");

	board.Randomize(75, 55);
	board.Instance();

	players.Init();

	auto x = 255 / 7;

	auto p1 = Player::Make(0, true, "Player 1");
	p1->spawnBonus = 1;
	auto p2 = Player::Make(x, false, "Player 2");

	for (int i=2; i<7; ++i)
		Player::Make(x*i, false, "Player " + std::to_string(i+1));

	players.atTurn = p1;

	MakeUnits();

	Ref<Unit> u;
	u = p1->Spawn("Warrior", {5,5});
	gui.Select(u);
	p1->Spawn("Horseman", {5,5});
	p1->Spawn("Horseman", {5,5});
	p1->Spawn("Horseman", {5,5});
	//p1->Spawn("Archer", {5,5});
	p1->Spawn("Pikeman",  {7,5});
	p1->Spawn("Army",  {9,5});

	p2->Spawn("Warrior", {6,6});
	p2->Spawn("Pikeman", {7,6});
	p2->Spawn("Pikeman", {7,6});

	int i = 7;
	for (auto p : Player::All())
	{
		p->Spawn("Settler", {8,++i});
	}

	gui.Init();

	conductor.Init();
}

MainFrame::~MainFrame()
{
	Log::Message(Log::sInfo, "MainFrame shutting down");

	conductor.Clear();
	gui.Clear();
	Unit::clear();
	Unit::clearcache();
	players.Clear();
	board.Clear();
}

void MainFrame::Display(sf::RenderWindow& rw)
{

	board.Display(rw);

	players.Display(rw);

	gui.Display(rw);

	conductor.Display(rw);

	auto dur = std::chrono::duration_cast<std::chrono::microseconds>(t3 - t2).count();
	fps = 1'000'000.0f / (float)dur;
	if (fps != fps)
		fps = 15;
	if (fps > 10'000)
		fps = 15;
	if (fps < 0)
		fps = 15;

	old_fps  = 0.99f * old_fps + 0.01f * fps;

	auto fps_s = std::to_string((int)(old_fps + 0.5f));

	if (show_fps)
	{
		text.setString(fps_s);
		text.setCharacterSize(14);
		text.setStyle(0);
		text.setFillColor(sf::Color::Black);
		text.setPosition({5, 5});
		rw.draw(text);
		text.setFillColor(sf::Color::White);
		text.setPosition({4, 4});
		rw.draw(text);
	}

	//rw.setTitle(fps_s);
}

bool MainFrame::Done() const
{
	return wantsQuit;
}

void MainFrame::Update([[maybe_unused]] int ms)
{
	conductor.Update(ms);
	gui.Update(ms);
	players.Update(ms);
	board.Update(ms);

	static bool first = true;

	if (first)
		;
		//gui.Recalc();

	first = false;

	t1 = t2;
	t2 = t3;
	t3 = std::chrono::high_resolution_clock::now();

}

bool MainFrame::ParseInput(sf::Event& e)
{
	if (const auto* keyPressed = e.getIf<sf::Event::KeyPressed>())    
	{
		if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) wantsQuit = true;

		if (keyPressed->scancode == sf::Keyboard::Scancode::F) 
			if (keyPressed->alt)
				show_fps = !show_fps;
	}

	if (const auto* mousePressed = e.getIf<sf::Event::MouseButtonPressed>())
	{
		int mx = mousePressed->position.x;
		int my = mousePressed->position.y;
		C35::Log::Message(C35::Log::sDebug, "clicked at " + std::to_string(mx) + "," + std::to_string(my));
	}

	bool ate = false;

	ate = ate || conductor.ParseInput(e) || gui.ParseInput(e) || players.ParseInput(e) || board.ParseInput(e);

	return ate;
}

FramePtr MakeMainFrame()
{
	return std::make_shared<MainFrame>();
}

}  // namespace C35
