
#pragma once

#include "pch.hpp"

class Atlas
{
public:
	Atlas() = default;

	void LoadJson(const std::string& file, bool add = false);
	void LoadAtlas(const std::string& file);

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


	std::map<std::string, Cut> cuts;
	std::map<std::string, sf::Image> images;
	std::map<std::string, Slice> slices;
	
};



