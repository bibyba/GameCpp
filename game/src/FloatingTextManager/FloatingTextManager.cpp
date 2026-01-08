#include "FloatingTextManager.h"
#include "Constants.h"

void FloatingTextManager::add(const std::string &str, const sf::Font &font, unsigned int size,
                              sf::Vector2f position, float lifetime, float rise, sf::Color color)
{
    TimedText t;
    t.text.setFont(font);
    t.text.setString(str);
    t.text.setCharacterSize(size);
    t.text.setFillColor(color);
    t.text.setStyle(sf::Text::Bold);
    t.text.setPosition(position);
    t.timer = lifetime;
    t.riseSpeed = rise;
    texts.push_back(t);
}

void FloatingTextManager::updateAndDraw(sf::RenderWindow &window, float dt)
{
    for (int i = 0; i < texts.size();)
    {
        texts[i].timer -= dt;
        texts[i].text.move(0.f, -texts[i].riseSpeed * dt);

        if (texts[i].timer <= 0.f)
        {
            texts.erase(texts.begin() + i);
        }
        else
        {
            window.draw(texts[i].text);
            ++i;
        }
    }
}
