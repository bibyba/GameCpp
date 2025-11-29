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

    void shoot(float x, float y, sf::Vector2f dir);

    void update(float dt, int W, int H);

    void draw(sf::RenderWindow &win);

    void clear();

private:
    sf::Vector2f normalize(sf::Vector2f v);
    sf::Vector2f snapDirection(sf::Vector2f dir);

    std::vector<Bullet> bullets;
};
