#pragma once
#include <SFML/Graphics.hpp>
#include "GameResources.h"
#include "Constants.h"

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

    float speedX = ENEMY_WALKING_SPEED;
    float speedY = ENEMY_FLYING_SPEED;
    int dirX = 1;
    int dirY = 1;

    int frame = 0;
    float animTimer = 0.f;
    float animSpeed = ENEMY_ANIM_SPEED;
    static const int FrameCount = ENEMY_FRAME_COUNT;
    int frameWidth = 0;
    int frameHeight = 0;

    int deathFrame = 0;
    float deathAnimTimer = 0.f;
    float deathAnimSpeed = ENEMY_DEATH_ANIM_SPEED;
    static const int DeathFrameCount = ENEMY_DEATH_FRAME_COUNT;
    int deathFrameWidth = 0;
    int deathFrameHeight = 0;

    bool alive = true;
    bool dying = false;

    void playDeathAnimation(float dt);
};