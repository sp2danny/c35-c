
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cstdlib>

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Window/Event.hpp>

#include <alib.hpp>

#include "Common.h"
#include "FrameSystem.h"
#include "FrameForwards.h"
#include "Unit.h"
#include "Player.h"
#include "Conductor.h"
#include "DLog.h"

namespace C35
{
struct Intro;
}

struct C35::Intro : C35::Frame
{
	Intro();
	~Intro();
	virtual void Display(sf::RenderWindow&) override;
	virtual bool Done() override;
	virtual void Update(int) override;
	virtual bool ParseInput(sf::Event&) override;

private:
	alib::CIS  back_cis;
	alib::AC   horsie_ac;
	alib::Refl horsie, back;
	bool       wantquit = false;

	void SetH();
};

C35::Intro::~Intro()
{
}

void C35::Intro::SetH()
{
	float xscale = WW / (float)back_cis.Width();
	float yscale = HH / (float)back_cis.Height();

	int i = 0;
	if (horsie)
		i = horsie.getat();
	horsie = horsie_ac.Refl("run", 90 + 45, rand() % 256);
	horsie.setPosition({500 * xscale, 350 * yscale});
	horsie.setat(i);
	//horsie.setScale({1.5f, 1.5f});
}

C35::Intro::Intro()
{
	back_cis.Load("img/back.bmp");
	back_cis.Instance(0);
	back = back_cis.Refl(0);
	back.setPosition({0, 0});
	float xscale = WW / (float)back_cis.Width();
	float yscale = HH / (float)back_cis.Height();
	back.setScale({xscale, yscale});
	horsie_ac.Load("img/walk.ad");
	horsie_ac.Instance(90);
	SetH();
}

void C35::Intro::Display(sf::RenderWindow& window)
{
	window.draw(back);
	window.draw(horsie);
}

bool C35::Intro::Done()
{
	return wantquit;
}

void C35::Intro::Update(int ms)
{
	horsie.Update(ms);
}

bool C35::Intro::ParseInput(sf::Event& e)
{
	if (const auto* keyPressed = e.getIf<sf::Event::KeyPressed>())
    {
		/**/ if (keyPressed->code == sf::Keyboard::Key::Escape)
			wantquit = true;
		else if (keyPressed->code == sf::Keyboard::Key::Enter)
			SetH();
		else if (keyPressed->code == sf::Keyboard::Key::Space)
			{ Log::Message(Log::sInfo, "intro done"); Push(MakeMainFrame()); }
	}
	return false;
}

//#include "Windows.h"

void Main([[maybe_unused]] const C35::StrVec& args)
{
	//(void)args;

	C35::Log::Message(C35::Log::sInfo, "Program start");

	srand((unsigned int)time(0));

	C35::WW = 1024;
	C35::HH = 768;

/* */
#ifdef NDEBUG
	const auto&   vms   = sf::VideoMode::getFullscreenModes();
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
				if (pc < pixcnt)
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

	C35::Frame::Init("C35");
	C35::Frame::Push(std::make_shared<C35::Intro>());

	C35::Frame::Run(window);
	C35::Frame::Shutdown();

	C35::Player::clear();
	C35::UnitType::clear();
	C35::Unit::clear();
	C35::Unit::clearcache();
	C35::Action::clear();

// std::cout << "\ndone.\n";
//#ifdef NDEBUG
	std::_Exit(0);
//#endif
}

C35::StrVec split(const std::string& s, char delim)
{
	C35::StrVec       result;
	std::stringstream ss{s};
	std::string       item;

	while (std::getline(ss, item, delim))
		result.push_back(item);

	return result;
}

#if !defined(CONSOLE) && defined(WINDOWS)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR cargs, int)
// int __cdecl WinMain(void*, void*, char* cargs, int)
{
	Main(split(cargs, ' '));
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


