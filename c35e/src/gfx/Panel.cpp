
#include "pch.hpp"

#include "Panel.h"

#include "NineSlice.h"

C35::Panel::Panel() = default;
C35::Panel::~Panel() = default;


void C35::Panel::Create(Atlas& atl, std::string_view pname, int w, int h)
{
	std::string s = std::string(pname);
	auto img = atl.Get(s);
	auto sl = atl.GetSlice(s);

	NineSlice s9;

	s9.LoadImage(img);
	s9.SetSlice(sl);

	Create(s9, w, h);
}

void C35::Panel::Create(NineSlice& s9, int w, int h)
{
	rtex = std::make_unique<sf::RenderTexture>();

	(*rtex) = s9.generate(w,h);
}

void C35::Panel::Update(int ms)
{
	refl.Update(ms);
}

bool C35::Panel::ParseInput(sf::Event&)
{
	return false;
}

void C35::Panel::Display(sf::RenderWindow& rw)
{
	if (!rtex) return;
	sf::Sprite spr{rtex->getTexture()};
	//sf::Transform tr;
	//tr.
	spr.setOrigin({(float)-pos.x, (float)-pos.y});
	rw.draw(spr);
}

bool C35::Panel::Done() const
{
	return false;
}

C35::Pos C35::Panel::Size() const
{
	if (!rtex) return {};

	auto sz = rtex->getSize();

	return {int(sz.x), int(sz.y)};
}

void C35::Panel::SetTitle(std::string)
{}

void C35::Panel::SetText(std::string)
{}

void C35::Panel::SetIcon(alib::Refl)
{}

void C35::Panel::Clear()
{
	rtex = nullptr;
}
