#pragma once
#include <SFML/Graphics.hpp>

class Score
{
public:
    Score(const sf::Font &font, int windowWidth);

    void add(float v);
    void updateText();
    void draw(sf::RenderWindow &win);
    float get() const { return value; }

private:
    float value = 0.f;
    sf::Text text;
};
