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
    int frameCount = HERO_FRAME_COUNT;
    int currentFrame = 0;

    float animTimer = 0.f;
    float frameTime = HERO_FRAME_TIME;

    int frameWidth = 0;
    int frameHeight = 0;

    bool isMoving = false;

    float jumpRotation = 0.f;
    bool jumping = false;
    float jumpSpinSpeed = HERO_JUMP_SPIN_SPEED;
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
    const float flyDuration = HERO_FLY_DURATION;
    float flyAcceleration = HERO_FLY_ACCELERATION;

    sf::Texture deathTexture;
    int deathFrame = 0;
    float deathAnimTimer = 0.f;
    float deathAnimSpeed = HERO_DEATH_ANIM_SPEED;

    static const int DeathFrameCount = HERO_DEATH_FRAME_COUNT;
    int deathFrameWidth = 0;
    int deathFrameHeight = 0;

    bool isSmall = false;
    float smallTimer = 0.f;
    const float smallDuration = HERO_SMALL_DURATION;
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