#include "UIHelpers.h"
#include "Constants.h" // чтобы были GAME_OVER_TEXT_SIZE и GAME_OVER_TEXT_COLOR

sf::Text createGameOverText(const sf::Font &font, int W, int H)
{
    sf::Text t;
    t.setFont(font);
    t.setString("GAME OVER");
    t.setCharacterSize(GAME_OVER_TEXT_SIZE);
    t.setFillColor(GAME_OVER_TEXT_COLOR);
    t.setStyle(sf::Text::Bold);

    auto b = t.getLocalBounds();
    t.setOrigin(b.left + b.width * 0.5f, b.top + b.height * 0.5f);
    t.setPosition(W * 0.5f, H * 0.5f);

    return t;
}
