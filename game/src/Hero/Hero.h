#ifndef HERO_H
#define HERO_H

#include <SFML/Graphics.hpp>
#include "GameResources.h"
#include "FloatingTextManager.h"
#include "Constants.h"

class Hero
{
public:
    sf::Sprite sprite;
    float x = 0.f;
    float y = 0.f;
    float w = 0.f;
    float h = 0.f;

    sf::Texture heroTexture;
    int frameCount = 10;
    int currentFrame = 0;

    float animTimer = 0.f;
    float frameTime = 0.035f;

    int frameWidth = 0;
    int frameHeight = 0;

    bool isMoving = false;

    float jumpRotation = 0.f;
    bool jumping = false;
    float jumpSpinSpeed = 0.85f;
    int spinDir = 1;
    int facingDir = 1;

    bool flyingJustEnded = false;
    bool musicstart = false;

    float bulletSpeed = BULLET_SPEED;
    float bulletCoolDown = BULLET_SHOOT_COOLDOWN;

    bool facingRight = true;
    float vSpeed = 0.f;
    bool onPlatform = false;
    float platformSpeedX = 0.f;

    bool isAlive = true;
    bool dying = false;

    bool invincible = false;
    bool flyingUp = false;
    float flyTimer = 0.f;
    const float flyDuration = 4.f;
    float flyAcceleration = -1700.f;

    sf::Texture deathTexture;
    int deathFrame = 0;
    float deathAnimTimer = 0.f;
    float deathAnimSpeed = 0.08f;

    static const int DeathFrameCount = 6;
    int deathFrameWidth = 0;
    int deathFrameHeight = 0;

    bool isSmall = false;
    float smallTimer = 0.f;
    const float smallDuration = 6.f;
    sf::Vector2f originalScale;

    float shieldBlink = 0.f;

    sf::CircleShape shield;
    float shieldPulse = 0.f;

    void init(const GameResources &resources,
              int windowWidth,
              float bottomY);

    void move(float dt, int windowWidth, float speed, float mouseX);
    void moveBy(float dirX, float dirY, float speed, float dt);
    void applyGravity(float dt);
    void jump();
    bool landing(float platX, float platY, float platW, float platH, float dt);

    void activateSmall();
    void updateSmall(float dt);
    void updatePowerUp(float dt);
    void activateFlyPowerUp(FloatingTextManager &floatingTextManager, const GameResources &resources);

    void initShield();
    void updateShield(float dt);
    void drawShield(sf::RenderWindow &window);

    void die(GameResources &resources);
    bool loadDeathTexture();
    void playDeathAnimation(float dt);

    void draw(sf::RenderWindow &window);
    void updateAnimation(float dt);
};

#endif