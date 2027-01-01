

#pragma once

#include "pch.hpp"

#include <alib.hpp>

#include "FrameSystem.h"
#include "Atlas.h"
#include "NineSlice.h"

namespace C35
{

class Panel : DisplayObject
{
public:
	Panel();
	~Panel();

	void Create(Atlas&, std::string_view, int, int);
	void Create(NineSlice&, int, int);

	void Update(int) override;
	bool ParseInput(sf::Event&) override;
	void Display(sf::RenderWindow&) override;
	bool Done() const override;

	Pos Size() const;

	Pos& Position() { return pos; }

	void SetTitle(std::string);
	void SetText(std::string);

	void SetIcon(alib::Refl);

	void Clear();

private:

	std::unique_ptr<sf::RenderTexture> rtex;

	std::string title;
	std::vector<std::string> lines;

	alib::Refl refl;

	Pos pos;

};


}

