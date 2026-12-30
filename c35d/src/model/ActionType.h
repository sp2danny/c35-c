
#pragma once

#include "pch.hpp"

namespace C35 {

enum class ActionType { Goto, Fortify };

inline std::string_view ActionName(ActionType type)
{
    switch (type)
    {
        case ActionType::Goto:
            return "goto";
        case ActionType::Fortify:
            return "fortify";
    }
    return {};
}

}
