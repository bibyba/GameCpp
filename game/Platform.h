#pragma once
#include <SFML/Graphics.hpp>

class Platform
{
public:
    float x{}, y{};
    float w{}, h{};
    sf::Sprite sprite;

    bool moving = false;
    float dx = 0.f;
    float dxFrame = 0.f;

    Platform() = default;
    void init(const sf::Sprite &spr, float px, float py, bool isMoving = false, float speed = 0.f);
};
