
#include "pch.hpp"

#include "Button.h"

using namespace std::literals;

C35::Button::Button()
{
	isselected = false;
	isenabled = false;
}

C35::Button::~Button() = default;

void C35::Button::Base(Atlas& atlas, std::string_view buttonName, int W, int H, float icoScale)
{
	normal    = atlas.Get( "buttons/"s + buttonName + "/normal"s );
	highlit   = atlas.Get( "buttons/"s + buttonName + "/hover"s );
	pressed   = atlas.Get( "buttons/"s + buttonName + "/pressed"s );
	selected  = atlas.Get( "buttons/"s + buttonName + "/selected"s );
	disabled  = atlas.Get( "buttons/"s + buttonName + "/disabled"s );

	Width = W;
	Height = H;

	iconScale = icoScale;

	isselected = ishover = false;
	isenabled = true;
}


void C35::Button::Create(Atlas& atlas, std::string_view buttonName, std::string_view iconName, int W, int H, float icoScale)
{
	Base(atlas, buttonName, W, H, icoScale);

	auto iconImg = atlas.Get( "icons/"s + iconName );

	cis.LoadImage(iconImg);
	icon = cis.Refl(0);
}

void C35::Button::Create(Atlas& atlas, std::string_view buttonName, alib::Refl iconRefl, int W, int H, float icoScale)
{
	Base(atlas, buttonName, W, H, icoScale);

	icon = iconRefl;
}


void C35::Button::Clear()
{
	normal    = sf::Image{};
	highlit   = sf::Image{};
	pressed   = sf::Image{};
	selected  = sf::Image{};
	disabled  = sf::Image{};

	cis.Clear();
	icon.Clear();
	callback = nullptr;

	isselected = isenabled = ishover = false;
}

void C35::Button::Update(int ms)
{
	icon.Update(ms);

	if (pressedRemaining > 0.f) {
		pressedRemaining -= (ms/1000.0);
		if (pressedRemaining <= 0.f) {
			pressedRemaining = 0.f;
			if (isdelayed && isenabled && callback)
				callback();
		}
	}
}

void C35::Button::Press()
{
	pressedRemaining = 0.3f;
	if (callback && !isdelayed)
		callback();
}

void C35::Button::SetPosition(Pos p)
{
	x = p.x; y = p.y;
}
void C35::Button::SetPosition(int xx, int yy)
{
	x = xx; y = yy;
}

auto C35::Button::ParseInputAlt(sf::Event& e)
	-> EventResult
{
	const auto* mouseMoved = e.getIf<sf::Event::MouseMoved>();
	const auto* mousePressed = e.getIf<sf::Event::MouseButtonPressed>();

	bool ate = false, pressed = false;

	int mx, my;

	if (mouseMoved)
	{
		mx = mouseMoved->position.x;
		my = mouseMoved->position.y;

		ishover = false;
		if ((mx > x) && (mx < (x+Width)) && (my > y) && (my < (y+Height)))
		{
			ishover = true;
			ate = true;
		}
	}

	if (mousePressed)
	{
		mx = mousePressed->position.x;
		my = mousePressed->position.y;

		if ((mx > x) && (mx < x+Width) && (my > y) && (my < y+Height))
		{
			pressed = isenabled;
			ate = true;
		}
	}

	if (pressed)
		Press();

	return {ate, pressed};
}


bool C35::Button::ParseInput(sf::Event& e)
{
	auto res = ParseInputAlt(e);
	return res.ate;
}

//	sf::Image normal, highlit, pressed, selected, disabled;

void C35::Button::Display(sf::RenderWindow& rw)
{
	sf::Texture tex;

	sf::Vector2u sz;

	auto set = [&](sf::Image& i)
	{
		sz =i.getSize();
		(void)tex.resize(sz);
		tex.update(i);
	};

	if (!isenabled)
	{
		set(disabled);
	}
	else if (pressedRemaining > 0.f)
	{
		set(pressed);
	}
	else if (isselected)
	{
		set(selected);
	}
	else if (ishover)
	{
		set(highlit);
	}
	else
	{
		set(normal);
	}

	sf::Sprite spr{tex};

	sf::Vector2f scale, pos;
	scale.x = float(Width)  / float(sz.x);
	scale.y = float(Height) / float(sz.y);

	spr.setScale(scale);

	pos.x = x;
	pos.y = y;

	spr.setPosition(pos);

	//spr.Draw(rw);
	rw.draw(spr);

}

void C35::Button::Callback(CB cb)
{
	callback = cb;
}

void C35::Button::Enabled(bool b) { isenabled = b; }
bool C35::Button::Enabled() { return isenabled; }

void C35::Button::Selected(bool b) { isselected = b; }
bool C35::Button::Selected() { return isselected; }

