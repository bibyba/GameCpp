#include "Enemy.h"
#include <cmath>

Enemy::Enemy(const GameResources &resources)
{
    platMonsterTexture = resources.platformMonster;
    flyMonsterTexture = resources.flyMonster;
    deathTexture = resources.enemyDeath;
}

bool Enemy::load(float startX, float startY, float leftBound, float rightBound,
                 EnemyType t, float topBound, float bottomBound)
{
    type = t;

    if (type == EnemyType::Walking)
    {
        sprite.setTexture(platMonsterTexture);
    }
    else if (type == EnemyType::Flying)
    {
        sprite.setTexture(flyMonsterTexture);
    }

    frameWidth = sprite.getTexture()->getSize().x / FrameCount;
    frameHeight = sprite.getTexture()->getSize().y;
    deathFrameWidth = deathTexture.getSize().x / DeathFrameCount;
    deathFrameHeight = deathTexture.getSize().y;

    sprite.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));
    sprite.setOrigin(frameWidth / 2.f, frameHeight / 2.f);

    x = startX;
    y = startY;
    leftX = leftBound;
    rightX = rightBound;
    topY = topBound;
    bottomY = bottomBound;

    sprite.setPosition(x, y);
    return true;
}

void Enemy::update(float dt, float cameraShift, float screenWidth, float screenHeight)
{
    if (dying)
    {
        playDeathAnimation(dt);
        return;
    }
    else if (alive)
    {
        if (type == EnemyType::Walking)
        {
            x += speedX * dirX * dt;
            if (x > rightX)
                dirX = -1;
            else if (x < leftX)
                dirX = 1;
        }
        else if (type == EnemyType::Flying)
        {
            x += speedX * dirX * dt;

            float amplitude = screenHeight * ENEMY_FLY_AMPLITUDE_MULTIPLIER;
            float frequency = ENEMY_FLY_FREQUENCY;
            y += amplitude * std::sin(frequency * x / ENEMY_FLY_FREQUENCY_DIVISOR) * dt;

            y += cameraShift / ENEMY_CAMERA_SHIFT_DIVISOR;

            if (x < ENEMY_OFFSCREEN_LEFT_OFFSET || x > screenWidth + ENEMY_OFFSCREEN_RIGHT_OFFSET ||
                y < ENEMY_OFFSCREEN_TOP_OFFSET || y > screenHeight + ENEMY_OFFSCREEN_BOTTOM_OFFSET)
            {
                alive = false;
                dying = false;
                sprite.setColor(sf::Color(255, 255, 255, 0));
                return;
            }

            if (x > screenWidth)
            {
                x = screenWidth;
                dirX = -1;
            }
            else if (x < 0.f)
            {
                x = 0.f;
                dirX = 1;
            }
        }

        animTimer += dt;
        if (animTimer >= animSpeed)
        {
            animTimer = 0.f;
            frame = (frame + 1) % FrameCount;

            if (type == EnemyType::Walking)
            {
                sprite.setTexture(platMonsterTexture);
            }
            else if (type == EnemyType::Flying)
            {
                sprite.setTexture(flyMonsterTexture);
            }

            sprite.setTextureRect(sf::IntRect(frame * frameWidth, 0, frameWidth, frameHeight));
        }

        sprite.setScale(dirX == 1 ? -1.f : 1.f, 1.f);
        sprite.setOrigin(frameWidth / 2.f, frameHeight / 2.f);
    }

    y += cameraShift;
    sprite.setPosition(x, y);
}

void Enemy::playDeathAnimation(float dt)
{
    float deathAnimModifier = ENEMY_DEATH_ANIM_MODIFIER;

    deathAnimTimer += dt;
    if (deathAnimTimer >= deathAnimSpeed * deathAnimModifier)
    {
        deathAnimTimer = 0.f;

        if (deathFrame < DeathFrameCount - 1)
        {
            deathFrame++;
            sprite.setTexture(deathTexture);
            sprite.setTextureRect(sf::IntRect(
                deathFrame * deathFrameWidth,
                0,
                deathFrameWidth,
                deathFrameHeight));
            sprite.setOrigin(deathFrameWidth / 2.f, deathFrameHeight / 2.f);
        }
        else
        {
            dying = false;
            alive = false;
            sprite.setColor(sf::Color(255, 255, 255, 0));
        }
    }
}

bool Enemy::collidesWith(const sf::Shape &shape) const
{
    if (!alive || dying)
        return false;

    return sprite.getGlobalBounds().intersects(shape.getGlobalBounds());
}

void Enemy::die()
{
    if (!alive || dying)
        return;

    dying = true;
    deathFrame = 0;
    deathAnimTimer = 0.f;

    sprite.setTexture(deathTexture);
    sprite.setTextureRect(sf::IntRect(0, 0, deathFrameWidth, deathFrameHeight));
    sprite.setOrigin(deathFrameWidth / 2.f, deathFrameHeight / 2.f);
}

void Enemy::draw(sf::RenderWindow &window)
{
    if (alive || dying)
        window.draw(sprite);
}
