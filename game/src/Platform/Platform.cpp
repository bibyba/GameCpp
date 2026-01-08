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
    w = b.width / (fake ? PLATFORM_FAKE_FRAME_COUNT : 1.f);
    h = b.height;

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
        if (fakeFrame > PLATFORM_FAKE_LAST_FRAME)
            fakeFrame = 4;
        sprite.setTextureRect(sf::IntRect(int(fakeFrame * w), 0, int(w), int(h)));
    }
}
