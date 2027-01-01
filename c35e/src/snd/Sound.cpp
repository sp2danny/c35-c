
#include "pch.hpp"

#include "Sound.h"



C35::Sound::Sound() = default;
C35::Sound::~Sound() = default;

void C35::Sound::Load(std::string_view sv)
{
	std::string name{sv};
	(void)
	sounds[name].loadFromFile(name);
}

void C35::Sound::Play(std::string_view name, float)
{
	auto& bf = sounds[std::string{name}];

	static int i = 0;

	i = (i+1) % 3;

	buff[i] = std::make_unique<sf::Sound>(bf);
	buff[i]->play();
}

void C35::Sound::LoopBG(std::string_view, float)
{}

void C35::Sound::StopBG()
{}

void C35::Sound::MasterVolume(float f)
{
	master = f;
}

void C35::Sound::Clear()
{
	sounds.clear();
	for (auto& p : buff)
		p = nullptr;
}

