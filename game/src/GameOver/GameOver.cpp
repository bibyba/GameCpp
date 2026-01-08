#include "GameOver.h"

GameOver::GameOver() {}

void GameOver::init(const sf::Font &font, int windowWidth, int windowHeight)
{
    text.setFont(font);
    text.setString("GAME OVER");
    text.setCharacterSize(64);
    text.setFillColor(sf::Color::Red);

    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
    text.setPosition(windowWidth / 2.f, windowHeight / 2.f);

    timer.restart();
    finished = false;
}

void GameOver::show(sf::RenderWindow &window)
{
    window.clear();
    window.draw(text);
    window.display();
}
