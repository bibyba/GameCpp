#include "Platform.h"

void Platform::init(const sf::Sprite &spr, float px, float py, bool isMoving, float speed)
{
    sprite = spr;
    x = px;
    y = py;
    moving = isMoving;
    dx = speed;

    sf::FloatRect b = sprite.getGlobalBounds();
    w = b.width;
    h = b.height;

    sprite.setPosition(x, y);
}
