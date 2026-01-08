#pragma once
#include <SFML/Graphics.hpp>

class GameOver
{
public:
    GameOver();

    void init(const sf::Font &font, int windowWidth, int windowHeight);
    void show(sf::RenderWindow &window);

private:
    sf::Text text;
    sf::Clock timer;
    bool finished = false;
};
