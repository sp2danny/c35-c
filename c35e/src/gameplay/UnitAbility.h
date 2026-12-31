
#pragma once

#include "pch.hpp"

namespace C35 {

enum class AbilityType { Move, Attack, Fortify, Found, Work };

inline std::string_view ActionName(AbilityType type)
{
    switch (type)
    {
        case AbilityType::Move:    return "goto";
        case AbilityType::Attack:  return "attack";
        case AbilityType::Fortify: return "fortify";
        case AbilityType::Found:   return "found";
        case AbilityType::Work:    return "work";
    }
    return {};
}

}
