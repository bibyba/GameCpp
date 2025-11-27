#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>

#include "Constants.h"

struct Bullet
{
    sf::CircleShape shape;
    sf::Vector2f dir;
    float speed;
};

class BulletSystem
{
public:
    BulletSystem() = default;

    // Создать пулю
    void shoot(float x, float y, sf::Vector2f dir);

    // Обновление всех пуль
    void update(float dt, int W, int H);

    // Отрисовка всех пуль
    void draw(sf::RenderWindow &win);

    // Очистка всех пуль
    void clear();

private:
    sf::Vector2f normalize(sf::Vector2f v);
    sf::Vector2f snapDirection(sf::Vector2f dir);

    std::vector<Bullet> bullets;
};
