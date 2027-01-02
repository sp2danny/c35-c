
#pragma once

#include "pch.hpp"

#include <alib.hpp>

#include "Atlas.h"

namespace C35
{

class NineSlice
{
public:
	NineSlice();
	~NineSlice();

	void LoadImage(sf::Image);
	void LoadImage(std::string_view);

	void SetSlice(Atlas::Slice);
	void SetSlice(int, int, int, int);

	sf::RenderTexture generate(int, int, float = 1.f);

private:

	// margins
	[[maybe_unused]]
	int left,top,right,bottom;

	sf::Image img;

};






}