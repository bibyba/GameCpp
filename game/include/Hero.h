#ifndef HERO_H
#define HERO_H

#include <SFML/Graphics.hpp>

class Hero
{
public:
    sf::Sprite sprite;
    float x = 0, y = 0;
    float w = 0, h = 0;
    float vSpeed = 0.f;

    // Новые поля:
    bool onPlatform = false;
    float platformSpeedX = 0.f;

    void init(const sf::Sprite &spr, int windowWidth, float bottomY);
    bool landing(float platX, float platY, float platW, float platH, float dt);
    void jump();
    void move(float dt, int windowWidth, float speed);
    void applyGravity(float dt);
    void draw(sf::RenderWindow &win);
    void moveBy(float dirX, float dirY, float speed, float dt);
};

#endif
