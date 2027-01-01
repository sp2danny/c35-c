
#include "pch.hpp"

#include "Atlas.h"

#include "json.hpp"

void Atlas::LoadJson(const std::string& file, bool add)
{

	using nlohmann::json;

	std::ifstream f(file);
	json data = json::parse(f);

	if (!add) {
		cuts.clear();
		slices.clear();
	}

	for (auto&& item : data["assets"].items())
	{
		Cut c;
		std::string key = item.key();
		auto&& i = item.value()["rect"];
		c.x = i[0];
		c.y = i[1];
		c.w = i[2];
		c.h = i[3];

		if (item.value().contains("slice_margins"))
		{
			auto&& i = item.value()["slice_margins"];
			Slice s;
			s.x1 = i[0];
			s.y1 = i[1];
			s.x2 = i[2];
			s.y2 = i[3];
			slices[key] = s;
		}

		cuts[key] = c;
	}
}

void Atlas::LoadAtlas(const std::string& file)
{
	bool ok = atlas.loadFromFile(file);
	if (!ok) throw "no such image";
}

void Atlas::Clear()
{
	cuts.clear();
	images.clear();
	slices.clear();
}

Atlas::Slice Atlas::GetSlice(const std::string& name)
{
	auto i = slices.find(name);
	if (i != slices.end())
		return i->second;
	return {};
}

sf::Image Atlas::Get(const std::string& name)
{
	auto i1 = images.find(name);
	if (i1 != images.end())
		return i1->second;

	auto i2 = cuts.find(name);
	if (i2 == cuts.end())
		return {};

	Cut c = i2->second;

	sf::IntRect subRect({c.x, c.y}, {c.w,c.h});
	sf::Vector2u size{(uint)subRect.size.x, (uint)subRect.size.y};

	sf::Image cropped(size);

	bool ok = cropped.copy(atlas, {0, 0}, subRect);
	if (!ok)
		return {};

	images[name] = cropped;

	return cropped;
}




