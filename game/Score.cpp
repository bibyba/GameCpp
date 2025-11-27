#include "Score.h"
#include "Constants.h"

Score::Score(const sf::Font &font, int W)
{
    text.setFont(font);
    text.setCharacterSize(SCORE_TEXT_SIZE);
    text.setFillColor(SCORE_TEXT_COLOR);
    text.setStyle(sf::Text::Bold);
    text.setPosition(W - SCORE_TEXT_OFFSET_X, SCORE_TEXT_OFFSET_Y);
    updateText();
}

void Score::add(float v)
{
    value += v;
    updateText();
}

void Score::updateText()
{
    text.setString("Score: " + std::to_string(int(value)));
}

void Score::draw(sf::RenderWindow &win)
{
    win.draw(text);
}
