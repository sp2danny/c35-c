
#pragma once

#include "pch.hpp"

#include "Board.h"
#include "FrameSystem.h"
#include "Player.h"

namespace C35 {

class GamePlay : public InputTarget {
public:
    explicit GamePlay() {}
    void Select(Ref<Unit> unit) { selected = unit; }
    Ref<Unit> Selected() const { return selected; }
    bool ParseInput(sf::Event&) override;
    Ref<Player> pak;

    Ref<Unit> selected;
};

inline GamePlay gameplay;

}
