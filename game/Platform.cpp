#include "Platform.h"

void Platform::init(const sf::Sprite &spr, float px, float py)
{
    sprite = spr;
    x = px;
    y = py;

    sf::FloatRect b = sprite.getGlobalBounds();
    w = b.width;
    h = b.height;

    sprite.setPosition(x, y);
}
