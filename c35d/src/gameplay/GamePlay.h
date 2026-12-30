
#pragma once

#include "pch.hpp"

#include "Board.h"
#include "FrameSystem.h"
#include "Player.h"

namespace C35 {

class GamePlay : public InputTarget {
public:
    explicit GamePlay(Board& board) : board(board) {}
    void Select(Ref<Unit> unit) { selected = unit; }
    Ref<Unit> Selected() const { return selected; }
    bool ParseInput(sf::Event&) override;
    Ref<Player> pak;

    Board& board;
    Ref<Unit> selected;
};

}
