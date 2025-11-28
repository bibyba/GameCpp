#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

struct TimedText
{
    sf::Text text;
    float timer;     // время жизни в секундах
    float riseSpeed; // скорость движения вверх
};

class FloatingTextManager
{
public:
    FloatingTextManager() = default;

    // Добавляем новую надпись
    void add(const std::string &str, const sf::Font &font, unsigned int size,
             sf::Vector2f position, float lifetime = 1.f, float rise = 50.f, sf::Color color = sf::Color(255, 165, 0));

    // Обновляем и рисуем все активные надписи
    void updateAndDraw(sf::RenderWindow &window, float dt);

private:
    std::vector<TimedText> texts;
};
