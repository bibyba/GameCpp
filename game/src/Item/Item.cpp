#include "Item.h"

Item::Item(ItemType t, const sf::Sprite &spr, float px, float py)
{
    type = t;
    sprite = spr;
    x = px;
    y = py;

    w = sprite.getGlobalBounds().width;
    h = sprite.getGlobalBounds().height;

    sprite.setOrigin(w / 2.f, h / 2.f);
    sprite.setPosition(x, y);
}

bool Item::checkCollision(float heroX, float heroY, float heroW, float heroH)
{
    if (collected)
        return false;

    float left = heroX - heroW / 2.f;
    float right = heroX + heroW / 2.f;
    float top = heroY - heroH / 2.f;
    float bottom = heroY + heroH / 2.f;

    float itemLeft = x - w / 2.f;
    float itemRight = x + w / 2.f;
    float itemTop = y - h / 2.f;
    float itemBottom = y + h / 2.f;

    if (right > itemLeft && left < itemRight && bottom > itemTop && top < itemBottom)
    {
        collected = true;
        return true;
    }

    return false;
}

void Item::draw(sf::RenderWindow &window)
{
    if (!collected)
        window.draw(sprite);
}
