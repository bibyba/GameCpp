#pragma once
#include "Constants.h"
#include <SFML/Graphics.hpp>
#include <vector>

struct TimedText
{
    sf::Text text;
    float timer;
    float riseSpeed;
};

class FloatingTextManager
{
public:
    FloatingTextManager() = default;

    void add(const std::string &str, const sf::Font &font, unsigned int size,
             sf::Vector2f position, float lifetime = FLOATING_TEXT_DEFAULT_LIFETIME, float rise = FLOATING_TEXT_DEFAULT_RISE_SPEED, sf::Color color = FLOATING_TEXT_DEFAULT_COLOR);

    void updateAndDraw(sf::RenderWindow &window, float dt);

private:
    std::vector<TimedText> texts;
};
