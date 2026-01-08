#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>

#include "Constants.h"
#include "Enemy.h"
#include <memory>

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
    bool bluster = false;

    void shoot(float x, float y, sf::Vector2f dir, float speed);

    void update(float dt, int W, int H);

    void draw(sf::RenderWindow &win);

    void clear();

    std::vector<Bullet> &getBullets();

private:
    sf::Vector2f normalize(sf::Vector2f v);
    sf::Vector2f snapDirection(sf::Vector2f dir);

    std::vector<Bullet> bullets;
};
