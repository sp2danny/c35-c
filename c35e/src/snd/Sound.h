
#pragma once

#include "pch.hpp"

namespace C35
{


class Sound
{
public:
	Sound();
	~Sound();

	void Load(std::string_view);
	void Play(std::string_view, float = 100.f);

	void LoopBG(std::string_view, float = 100.f);
	void StopBG();

	void MasterVolume(float);

	void Clear();

private:

	float master = 100.f;

	std::map<std::string, sf::SoundBuffer> sounds;

	std::array<std::unique_ptr<sf::Sound>, 3> buff;

};





}



