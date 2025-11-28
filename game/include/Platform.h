#pragma once
#include <SFML/Graphics.hpp>

class Platform
{
public:
    float x{}, y{};
    float w{}, h{};
    sf::Sprite sprite;
    float minX = 0.f;
    float maxX = 0.f;

    bool moving = false;
    float dx = 0.f;
    float dy = 0.f;
    float dxFrame = 0.f;
    int directionX = 1;

    bool ice = false;
    bool fake = false;

    // Для фейковой анимации
    int fakeFrame = 0;        // текущий кадр разрушения
    bool breaking = false;    // идет разрушение
    float breakTimer = 0.f;   // таймер между кадрами
    float breakDelay = 0.05f; // время между кадрами

    Platform() = default;

    void init(const sf::Sprite &spr,
              float px, float py,
              bool isMoving = false,
              float speedX = 0.f,
              bool isIce = false,
              bool isFake = false);

    void updateFakeAnimation(float dt);
};

/*
class Platform
{
public:
    float x{}, y{};
    float w{}, h{};
    sf::Sprite sprite;
    float minX = 0.f;
    float maxX = 0.f;

    bool moving = false;
    float dx = 0.f;
    float dy = 0.f;
    float dxFrame = 0.f;

    int directionX = 1;

    bool ice = false;
    bool fake = false;

    Platform() = default;
    void init(const sf::Sprite &spr,
              float px, float py,
              bool isMoving = false,
              float speedX = 0.f,
              bool isIce = false,
              bool isFake = false);
};
*/
