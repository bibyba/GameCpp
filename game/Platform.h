#pragma once
#include <SFML/Graphics.hpp>

class Platform
{
public:
    float x{}, y{};
    float w{}, h{};
    sf::Sprite sprite;

    Platform() = default;
    void init(const sf::Sprite &spr, float px, float py);
};
