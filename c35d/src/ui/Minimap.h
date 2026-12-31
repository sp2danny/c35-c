
#pragma once

#include "pch.hpp"

#include "FrameSystem.h"

#include "alib.hpp"

namespace C35
{

class Minimap : public Frame
{
public:
	Minimap();
	~Minimap();

	void Init(int, int);

	virtual void Display(sf::RenderWindow&) override;
	virtual void Update(int) override;
	virtual bool ParseInput(sf::Event&) override;

	void Recalc();

	std::string Tooltip() const;

private:


	alib::Refl r_g, r_s, r_c, r_d, r_m, r_n, r_o, r_p, r_r;
	alib::CIS  c_g, c_s, c_c, c_d, c_m, c_n, c_o, c_p, c_r;

	int x, y;
	[[maybe_unused]] int mx, my;
	int pw, ph;
	sf::RenderTexture tex;
};

inline Minimap mm;

}  // namespace C35
