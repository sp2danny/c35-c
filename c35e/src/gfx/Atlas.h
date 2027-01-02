
#pragma once

#include "pch.hpp"

namespace C35
{

class Atlas
{
public:
	Atlas() = default;

	void LoadAtlas(const std::string& json, const std::string& image, const std::string& prefix = "");

	void Clear();

	sf::Image Get(const std::string&);

	struct Slice
	{
		int x1,y1, x2,y2;
	};

	Slice GetSlice(const std::string&);


private:

	sf::Image atlas;

	struct Cut
	{
		int x,y,w,h;
	};

	struct Image
	{
		sf::Image img;
		std::optional<Slice> slice;
	};

	std::map<std::string, Image> images;	
};

}

