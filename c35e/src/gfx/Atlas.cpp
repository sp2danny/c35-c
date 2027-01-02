
#include "pch.hpp"

#include "Atlas.h"

#include "json.hpp"

#include "DLog.h"

void C35::Atlas::LoadAtlas(const std::string& jsonFile, const std::string& imageFile, const std::string& prefix)
{
	sf::Image atlas;
	bool ok = atlas.loadFromFile(imageFile);
	if (!ok) throw "no such image";

	using nlohmann::json;

	json data;

	{
		std::ifstream f(jsonFile);
		data = json::parse(f);
	}

	for (auto&& item : data["assets"].items())
	{
		Cut c;
		std::string key = item.key();
		auto&& i = item.value()["rect"];
		c.x = i[0]; c.y = i[1];
		c.w = i[2]; c.h = i[3];

		Image img;

		sf::IntRect subRect({c.x, c.y}, {c.w,c.h});
		sf::Vector2u size{(uint)subRect.size.x, (uint)subRect.size.y};

		sf::Image cropped(size);

		bool ok = cropped.copy(atlas, {0, 0}, subRect);
		if (!ok)
			throw "image blit fail";

		img.img = std::move(cropped);

		if (item.value().contains("slice_margins"))
		{
			auto&& i = item.value()["slice_margins"];
			Slice s;
			s.x1 = i[0];
			s.y1 = i[1];
			s.x2 = i[2];
			s.y2 = i[3];
			img.slice = s;
		}

		images[prefix + key] = std::move(img);
	}
}


void C35::Atlas::Clear()
{
	images.clear();
}

auto C35::Atlas::GetSlice(const std::string& name)
	-> Slice
{
	auto i1 = images.find(name);
	if (i1 != images.end())
		if (i1->second.slice)
			return *i1->second.slice;

	return {};
}

sf::Image C35::Atlas::Get(const std::string& name)
{
	auto i1 = images.find(name);
	if (i1 != images.end())
		return i1->second.img;

	return {};
}




