
#pragma once

#include "pch.hpp"

#include <alib.hpp>

#include "FrameSystem.h"
#include "Atlas.h"

namespace C35
{

class Button : public DisplayObject
{
public:
	Button();
	~Button();

	static void Init();
	static void Shutdown();

	void Create(Atlas&, std::string_view, std::string_view, int, int, float);

	void Create(Atlas&, std::string_view, alib::Refl, int, int, float);

	void Clear();

	void Update(int) override;

	void Press();

	void SetPosition(Pos);
	void SetPosition(int, int);

	struct EventResult { bool ate, clicked; }; 

	EventResult ParseInputAlt(sf::Event&);

	void Display(sf::RenderWindow&) override;

	using CB = auto (*) () -> void;

	void EnableDelayedCallback() { isdelayed = true; }

	void Callback(CB);

	void Enabled(bool);
	bool Enabled();

	void Selected(bool);
	bool Selected();

	virtual bool ParseInput(sf::Event&) override;

private:

	void Base(Atlas& atlas, std::string_view buttonName, int W, int H, float icoScale);


	sf::Image normal, highlit, pressed, selected, disabled;
	alib::CIS cis;
	alib::Refl icon;

	CB callback = nullptr;

	int x = 0;
	int y = 0;

	bool isselected, isenabled, ishover;
	bool isdelayed = false;

	int Width, Height;
	float iconScale;
	float pressedRemaining = 0.f;

};



}


