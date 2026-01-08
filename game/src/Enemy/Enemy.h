#pragma once
#include <SFML/Graphics.hpp>
#include "GameResources.h"

enum class EnemyType
{
    Walking,
    Flying
};

class Enemy
{
public:
    Enemy(const GameResources &resources);

    bool load(float startX, float startY, float leftBound, float rightBound,
              EnemyType type = EnemyType::Walking,
              float topBound = 0.f, float bottomBound = 0.f);

    void update(float dt, float cameraShift, float screenWidth, float screenHeight);
    void draw(sf::RenderWindow &window);

    const sf::Sprite &getSprite() const { return sprite; }

    void die();
    bool collidesWith(const sf::Shape &shape) const;

    bool isAlive() const { return alive; }
    bool isDying() const { return dying; }

private:
    sf::Texture platMonsterTexture;
    sf::Texture flyMonsterTexture;
    sf::Texture deathTexture;
    sf::Sprite sprite;
    EnemyType type;

    float x,
        y;
    float leftX, rightX;
    float topY, bottomY;

    float speedX = 80.f;
    float speedY = 60.f;
    int dirX = 1;
    int dirY = 1;

    int frame = 0;
    float animTimer = 0.f;
    float animSpeed = 0.12f;
    static const int FrameCount = 11;
    int frameWidth = 0;
    int frameHeight = 0;

    int deathFrame = 0;
    float deathAnimTimer = 0.f;
    float deathAnimSpeed = 0.22f;
    static const int DeathFrameCount = 6;
    int deathFrameWidth = 0;
    int deathFrameHeight = 0;

    bool alive = true;
    bool dying = false;

    void playDeathAnimation(float dt);
};