
#include "pch.hpp"

#include "Conductor.h"


C35::Conductor::Conductor() = default;

C35::Conductor::~Conductor() = default;

void C35::Conductor::Init() {}

void C35::Conductor::Display(sf::RenderWindow&)
{}

void C35::Conductor::Update(int)
{}

bool C35::Conductor::ParseInput(sf::Event&)
{
	return false;
}

void C35::Conductor::Clear()
{
}

bool C35::Conductor::Buisy() const
{
	return buisy;
}

void C35::Conductor::AnimateMovement(const MoveList& ml)
{
	(void)ml;
}

void C35::Conductor::AnimateBattle(const CombatResult& cr)
{
	(void)cr;
}


