#include "BulletSystem.h"

sf::Vector2f BulletSystem::normalize(sf::Vector2f v)
{
    float l = std::sqrt(v.x * v.x + v.y * v.y);
    if (l != 0)
    {
        v.x /= l;
        v.y /= l;
    }
    return v;
}

sf::Vector2f BulletSystem::snapDirection(sf::Vector2f dir)
{
    dir = normalize(dir);

    sf::Vector2f best = FIXED_DIRECTIONS[0];
    float maxDot = dir.x * best.x + dir.y * best.y;

    for (auto &d : FIXED_DIRECTIONS)
    {
        float dot = dir.x * d.x + dir.y * d.y;
        if (dot > maxDot)
        {
            maxDot = dot;
            best = d;
        }
    }
    return best;
}

void BulletSystem::shoot(float x, float y, sf::Vector2f dir)
{
    Bullet b;
    b.shape = sf::CircleShape(BULLET_RADIUS);
    b.shape.setOrigin(BULLET_RADIUS, BULLET_RADIUS);
    b.shape.setFillColor(sf::Color::Black);
    b.shape.setPosition(x, y);

    b.dir = snapDirection(dir);
    b.speed = BULLET_SPEED;

    bullets.push_back(b);
}

void BulletSystem::update(float dt, int W, int H)
{
    for (size_t i = 0; i < bullets.size();)
    {
        bullets[i].shape.move(bullets[i].dir * bullets[i].speed * dt);

        auto p = bullets[i].shape.getPosition();
        if (p.x < 0 || p.x > W || p.y < 0 || p.y > H)
            bullets.erase(bullets.begin() + i);
        else
            i++;
    }
}

void BulletSystem::draw(sf::RenderWindow &win)
{
    for (auto &b : bullets)
        win.draw(b.shape);
}

void BulletSystem::clear()
{
    bullets.clear();
}
