#include "Hero.h"
#include "Constants.h"

void Hero::init(const sf::Sprite &spr, int windowWidth, float bottomY)
{
    sprite = spr;
    w = sprite.getGlobalBounds().width;
    h = sprite.getGlobalBounds().height;

    sprite.setOrigin(w * 0.5f, h * 0.5f);

    x = windowWidth * 0.5f;
    y = bottomY - h * 0.5f;

    sprite.setPosition(x, y);
}

bool Hero::landing(float platX, float platY, float platW, float platH, float dt)
{
    float trim = w * HERO_COLLISION_TRIM;

    float left = x - w * 0.5f + trim;
    float right = x + w * 0.5f - trim;
    float bottom = y + h * 0.5f;
    float nextBottom = bottom + vSpeed * dt;

    float pLeft = platX;
    float pRight = platX + platW;
    float pTop = platY;

    return (vSpeed >= 0 &&
            bottom <= pTop + EPSILON &&
            nextBottom >= pTop - EPSILON &&
            right > pLeft &&
            left < pRight);
}

void Hero::jump()
{
    vSpeed = -HERO_JUMP_SPEED;
}

void Hero::move(float dt, int windowWidth, float speed)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    {
        sprite.setScale(-1.f, 1.f);
        x += speed * dt;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    {
        sprite.setScale(1.f, 1.f);
        x -= speed * dt;
    }

    if (x < 0)
        x = windowWidth;
    if (x > windowWidth)
        x = 0;

    sprite.setPosition(x, y);
}

void Hero::applyGravity(float dt)
{
    vSpeed += GRAVITY * dt;
    y += vSpeed * dt;
    sprite.setPosition(x, y);
}

void Hero::draw(sf::RenderWindow &win)
{
    win.draw(sprite);
}

void Hero::moveBy(float dirX, float dirY, float speed, float dt)
{
    x += dirX * speed * dt;
    y += dirY * speed * dt;
    sprite.setPosition(x, y);
}