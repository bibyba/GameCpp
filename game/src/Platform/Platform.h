#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"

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

    int fakeFrame = 0;
    bool breaking = false;
    float breakTimer = 0.f;
    float breakDelay = PLATFORM_BREAK_DELAY;

    Platform() = default;

    void init(const sf::Sprite &spr,
              float px, float py,
              bool isMoving = false,
              float speedX = 0.f,
              bool isIce = false,
              bool isFake = false);

    void updateFakeAnimation(float dt);
};
