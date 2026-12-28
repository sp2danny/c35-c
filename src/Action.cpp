
#include "pch.hpp"

#include "Action.h"

#include "DLog.h"

namespace C35 {

void RunAction(Ref<Action> a)
{
	Log::Message(Log::sInfo, a->name() );
}

void AddAction(alib::AC& ua, std::string name, std::string anim, std::string tt, int location, char shortcut)
{
	int id = Action::create();
	Action& a = *Action::lookup(id);
	a.name() = name;
	a.haveButton = true;
	a.haveShortcut = true;
	a.dynamicLocation = true;
	a.location = location;
	a.x = a.y = 0;
	a.button.AddDir(0, ua.Get(anim).Get(0).Get(0));
	a.button.AddDir(1, ua.Get(anim+"HL").Get(0).Get(0));
	a.button.Instance(0);
	a.tooltip = tt;
	a.shortcut = shortcut;
	a.onActivate = &RunAction;
}

} // namesapce C35

void C35::Action::AllOff()
{
	for (auto itr = Action::begin(); itr != Action::end(); ++itr)
	{
		itr->visible = false;
		itr->enabled = false;
	}
}

void C35::Action::Update(int)
{
	refl.setPosition({(float)x, (float)y});
}

bool C35::Action::ParseInput(sf::Event& event)
{
	if (!enabled) return false;
	auto rect = refl.Extent();

	auto inside = [](auto p, auto r) -> bool
	{
		if (p.x < r.left) return false;
		if (p.x > (r.left+r.width)) return false;
		if (p.y < r.top) return false;
		if (p.y > (r.top+r.height)) return false;
		return true;
	};

	const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
	
	if (keyPressed)
	{
		if (haveShortcut && (char)keyPressed->code == shortcut)
		{
			onActivate(ref());
			return true;
		}
	}

	const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>();

	if (mouseMoved)
	{
		if (inside(mouseMoved->position, rect))
		{
			refl = button.Refl(1, 0);
			return true;
		} else {
			refl = button.Refl(0, 0);
		}
	}

	const auto* mouseButtonPressed = event.getIf<sf::Event::MouseButtonPressed>();

	if (mouseButtonPressed)
	{
		if (inside(mouseButtonPressed->position, rect))
		{
			onActivate(ref());
			return true;
		}
	}
	return false;
}

void C35::Action::Display(sf::RenderWindow& rw)
{
	if (visible)
	{
		rw.draw(refl);
	}
}

bool C35::Action::Done()
{
	return false;
}

void C35::MakeActions()
{
	alib::AC ua;
	ua.Load("img/ActionBtn.ac");

	AddAction(ua, "goto", "Goto", "Goto location", 3, 'g');
	AddAction(ua, "fortify", "Fortify", "Dig in for improved defense", 3, 'f');

}

