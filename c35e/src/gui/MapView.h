
#pragma once

#include "pch.hpp"

#include "Repository.h"
#include "FrameSystem.h"
#include "Forwards.h"

namespace C35
{

class MapView : DisplayObject
{
public:
	MapView();
	~MapView();

	void Init();

	void Display(sf::RenderWindow&) override;

	void Update(int) override;

	bool ParseInput(sf::Event&) override;

	void Clear();

	void Select(Ref<Unit>);
	Ref<Unit> Selected() const { return selected; }


private:

	Ref<Unit> selected;

	struct Data;
	std::unique_ptr<Data> data;

};

inline MapView gui;

}  // namespace C35
