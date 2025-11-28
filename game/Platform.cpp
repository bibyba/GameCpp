#include <SFML/Graphics.hpp>
#include "Platform.h"

void Platform::init(
    const sf::Sprite &spr,
    float px,
    float py,
    bool isMoving,
    float speedX,
    bool isIce,
    bool isFake)
{
    sprite = spr;
    x = px;
    y = py;
    moving = isMoving;
    dx = speedX;
    ice = isIce;
    fake = isFake;

    sf::FloatRect b = sprite.getGlobalBounds();
    w = b.width / (fake ? 5.f : 1.f); // если фейковая платформа — делим ширину на 5 кадров
    h = b.height;

    // Для фейковой платформы ставим первый кадр
    sprite.setTextureRect(sf::IntRect(0, 0, int(w), int(h)));
    sprite.setPosition(x, y);

    fakeFrame = 0;
    breaking = false;
    breakTimer = 0.f;
}

void Platform::updateFakeAnimation(float dt)
{
    if (!fake || !breaking)
        return;

    breakTimer += dt;
    if (breakTimer >= breakDelay)
    {
        breakTimer = 0.f;
        fakeFrame++;
        if (fakeFrame > 4)
            fakeFrame = 4; // последний кадр разрушения
        sprite.setTextureRect(sf::IntRect(int(fakeFrame * w), 0, int(w), int(h)));
    }
}

/*
void Platform::init(
    const sf::Sprite &spr,
    float px,
    float py,
    bool isMoving,
    float speedX,
    bool isIce,
    bool isFake)
{
    sprite = spr;
    x = px;
    y = py;
    moving = isMoving;
    dx = speedX;
    ice = isIce; // Новый параметр
    fake = isFake;

    sf::FloatRect b = sprite.getGlobalBounds();
    w = b.width;
    h = b.height;

    sprite.setPosition(x, y);
}
*/