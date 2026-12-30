
#include "pch.hpp"

#include "GamePlay.h"

namespace C35 {

bool GamePlay::ParseInput(sf::Event& e)
{
    const auto* click = e.getIf<sf::Event::MouseButtonPressed>();
    if (!click) return false;

    auto* hex = board.Pix(click->position.x + board.ox, click->position.y + board.oy);
    if (!hex) return false;

    if (click->button != sf::Mouse::Button::Left) {

        // Preserve the original map-editing prototype behavior.
        hex->mask ^= road;

        return true;
    }


    if (hex->units.empty()) {
        Select({});
    } else {
        auto it = std::find(hex->units.begin(), hex->units.end(), selected);
        if (it == hex->units.end() || ++it == hex->units.end())
            it = hex->units.begin();

        if ( (*it)->owner != pak)
            Select({});
        else
            Select(*it);
    }
    return true;
}

}
