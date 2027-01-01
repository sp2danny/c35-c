
#include "pch.hpp"

#include <alib.hpp>

#include "Common.h"
#include "FrameSystem.h"
#include "FrameForwards.h"
#include "DLog.h"
#include "Button.h"
#include "Atlas.h"

namespace C35
{
struct Intro;
}

struct C35::Intro : C35::Frame
{
	Intro();
	~Intro();
	virtual void Display(sf::RenderWindow&) override;
	virtual bool Done() const override;
	virtual void Update(int) override;
	virtual bool ParseInput(sf::Event&) override;

private:
	alib::CIS  back_cis;
	alib::AC   horsie_ac;
	alib::Refl horsie, back;
	bool       wantquit = false;
	float      xscale, yscale;

	alib::CIS  wreath;

	sf::Font   font;
	sf::Text   text;

	Button go;
	Atlas atl;

	bool ena = true;

	float del = 0.f;


	void SetH();
};

C35::Intro::~Intro()
{
}

void C35::Intro::SetH()
{
	int i = 0;
	if (horsie)
		i = horsie.getat();
	horsie = horsie_ac.Refl("run"s, 90 + 45, rand() % 256);
	horsie.setPosition({WW*0.83f, HH*0.87f});
	horsie.setat(i);
}

C35::Intro::Intro()
	: text(font)
{
	//	void Create(Atlas&, std::string_view, std::string_view, int, int, float);

	atl.LoadJson("img/gui/atlas.json");
	atl.LoadAtlas("img/gui/atlas.png");

	go.Create(atl, "rectangular", "attack", 120, 80, 0.8f);
	go.SetPosition(WW-140, HH-100);

	bool ok = font.openFromFile("img/cinzel.ttf");
	if (ok)
		text = sf::Text(font, " ");

	back_cis.Load("img/intro/back.png");
	if (!back_cis.Have()) {
		back_cis.Load("img/intro/back.bmp");
		back_cis.Instance(0);
	}
	back = back_cis.Refl(0);
	back.setPosition({0, 0});

	wreath.Load("img/intro/wreath.png");

	xscale = WW / (float)back_cis.Width();
	yscale = HH / (float)back_cis.Height();
	back.setScale({xscale, yscale});
	horsie_ac.Load("img/intro/walk.ad");
	horsie_ac.Instance(90);
	SetH();
}


namespace C35
{
[[maybe_unused]] const sf::Color charcoal      = {0x25, 0x27, 0x22};
[[maybe_unused]] const sf::Color dark_leather  = {0x38, 0x33, 0x2b};
[[maybe_unused]] const sf::Color aged_bronze   = {0x79, 0x64, 0x43};
[[maybe_unused]] const sf::Color antique_gold  = {0xc5, 0xa6, 0x6b};
}

// charcoal       #252722
// dark leather   #38332b
// aged bronze    #796443
// antique gold   #c5a66b
// parchment      #d9cba9
// ivory          #ede3cd


void C35::Intro::Display(sf::RenderWindow& window)
{
	window.draw(back);
	window.draw(horsie);


	auto r = wreath.Refl(0);
	r.setPosition({170, 35});
	r.setScale({0.14f, 0.14f});
	window.draw(r);

	text.setString("C35");
	text.setCharacterSize(80);
	text.setStyle(sf::Text::Bold);
	text.setFillColor(sf::Color::Black);
	text.setPosition({255, 24});
	window.draw(text);
	text.setFillColor(antique_gold);
	text.setOutlineColor(aged_bronze);
	text.setPosition({252, 21});
	window.draw(text);

	go.Display(window);

}

bool C35::Intro::Done() const
{
	return wantquit;
}

void C35::Intro::Update(int ms)
{
	horsie.Update(ms);
	go.Update(ms);

	if (del > 0.f)
	{
		del -= ms / 1000.f;
		if (del < 0.f) {
			Log::Message(Log::sInfo, "intro done");
			Push(MakeMainFrame());
		}
	}
}

bool C35::Intro::ParseInput(sf::Event& e)
{
	auto res = go.ParseInputAlt(e);

	bool want_next = res.clicked;

	if (const auto* keyPressed = e.getIf<sf::Event::KeyPressed>())
    {
		/**/ if (keyPressed->code == sf::Keyboard::Key::Escape)
			wantquit = true;
		else if (keyPressed->code == sf::Keyboard::Key::D)
			go.Enabled(ena = !ena);
		else if (keyPressed->code == sf::Keyboard::Key::Enter)
			SetH();
		else if (keyPressed->code == sf::Keyboard::Key::Space)
			want_next = true;

	}

	if (want_next) {
		go.Press();
		del = 0.45f;
	}

	return false;
}

//#include "Windows.h"

void Main([[maybe_unused]] const C35::StrVec& args)
{
	//(void)args;

	if (!args.empty())
		C35::Log::setFile(args[0], C35::Log::sInfo);

	C35::Log::Message(C35::Log::sInfo, "Program start c35e");

	srand((unsigned int)time(0));

	C35::WW = 1024;
	C35::HH = 768;

	const auto&   vms   = sf::VideoMode::getFullscreenModes();

	/* */
	for (const auto& x : vms)
	{
		std::string msg = std::to_string(x.size.x);
		msg += "x" + std::to_string(x.size.y);
		msg += " (" + std::to_string(x.bitsPerPixel) + " bpp)";
		//C35::Log::Message(C35::Log::sInfo, msg);
	}
	/* */


/* */
#ifdef NDEBUG
	//const auto&   vms   = sf::VideoMode::getFullscreenModes();
	bool          found = false;
	long long     pixcnt;
	sf::VideoMode vm;
	for (const auto& x : vms)
	{
		if ((int(x.size.x) >= C35::WW) && (int(x.size.y) >= C35::HH) && x.bitsPerPixel >= 24)
		{
			if (!found)
			{
				vm     = x;
				found  = true;
				pixcnt = x.size.x * x.size.y;
			}
			else
			{
				long long pc = x.size.x * x.size.y;
				if (pc > pixcnt)
				{
					pixcnt = pc;
					vm     = x;
				}
				if (pc == pixcnt)
				{
					if (x.bitsPerPixel < vm.bitsPerPixel)
					{
						pixcnt = pc;
						vm     = x;
					}
				}
			}
		}
	}
	if (!found) return;
	C35::WW = vm.size.x;
	C35::HH = vm.size.y;
	std::string msg = std::to_string(vm.size.x) + "x" + std::to_string(vm.size.y) + " ("
					  + std::to_string(vm.bitsPerPixel) + " bpp)";
	C35::Log::Message(C35::Log::sInfo, msg);

#endif
	/* */

#ifndef NDEBUG
	sf::VideoMode    vm(sf::Vector2u(C35::WW, C35::HH));
	sf::RenderWindow window(vm, "C35");
#else
	sf::RenderWindow window(vm, "C35", sf::State::Fullscreen);
#endif

	{
		C35::Frame::Init("C35");
		C35::Frame::Push(std::make_shared<C35::Intro>());

		C35::Frame::Run(window);

		C35::Frame::Shutdown();

	}

	C35::Log::Message(C35::Log::sInfo, "Shutting Down.");

	//std::_Exit(0);
}

#if !defined(CONSOLE) && defined(WINDOWS)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR cargs, int)
// int __cdecl WinMain(void*, void*, char* cargs, int)
{
	Main(C35::split(cargs, ' '));
	return 0;
}
#else
int main(int argc, char* argv[])
{
	C35::StrVec args;
	for (int i = 1; i < argc; ++i)
		args.push_back(argv[i]);
	Main(args);
}
#endif


