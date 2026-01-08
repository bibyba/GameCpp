#include "Hero.h"
#include "Constants.h"
#include <cmath>
#include "GameResources.h"

void Hero::init(const GameResources &resources,
                int windowWidth,
                float bottomY)
{
    heroTexture = resources.hero;

    frameCount = HERO_FRAME_COUNT;
    int totalLines = HERO_ANIM_LINES;

    frameWidth = heroTexture.getSize().x / frameCount;
    frameHeight = heroTexture.getSize().y / totalLines;

    sprite.setTexture(heroTexture);
    sprite.setTextureRect({0, 0, frameWidth, frameHeight});

    w = static_cast<float>(frameWidth);
    h = static_cast<float>(frameHeight);

    sprite.setOrigin(w * 0.5f, h * 0.5f);

    x = windowWidth * 0.5f;
    y = bottomY - h * 0.5f;
    sprite.setPosition(x, y);

    deathTexture = resources.heroDeath;
    deathAnimTimer = 0.f;
    deathFrame = 0;
    deathFrameWidth = deathTexture.getSize().x / DeathFrameCount;
    deathFrameHeight = deathTexture.getSize().y;

    initShield();
}

void Hero::activateFlyPowerUp(FloatingTextManager &floatingTextManager, const GameResources &resources)
{
    if (!flyingUp)
    {
        flyingUp = true;
        invincible = true;
        flyTimer = 0.f;
        sprite.setColor(sf::Color(173, 216, 230));

        floatingTextManager.add(
            "FLY MODE!",
            resources.font,
            HERO_FLY_TEXT_SIZE,
            sf::Vector2f(x, y - HERO_FLY_TEXT_OFFSET_Y),
            HERO_FLY_TEXT_LIFETIME,
            HERO_FLY_TEXT_RISE_SPEED,
            sf::Color::Cyan);
    }
}

void Hero::die(GameResources &resources)
{
    if (!isAlive || dying)
        return;

    if (!musicstart)
    {
        resources.gameHeroDieSound.stop();
        resources.gameHeroDieSound.play();
    }

    musicstart = true;

    dying = true;
    deathFrame = 0;
    deathAnimTimer = 0.f;

    sprite.setTexture(deathTexture);
    sprite.setTextureRect(sf::IntRect(0, 0, deathFrameWidth, deathFrameHeight));
    sprite.setOrigin(deathFrameWidth / 2.f, deathFrameHeight / 2.f);
}

void Hero::playDeathAnimation(float dt)
{
    if (!dying)
        return;

    deathAnimTimer += dt;
    if (deathAnimTimer >= deathAnimSpeed)
    {
        deathAnimTimer = 0.f;

        if (deathFrame < DeathFrameCount - 1)
        {
            deathFrame++;
            sprite.setTextureRect(sf::IntRect(deathFrame * deathFrameWidth, 0, deathFrameWidth, deathFrameHeight));
        }
        else
        {
            dying = false;
            isAlive = false;
            sprite.setColor(sf::Color(255, 255, 255, 0));
        }
    }
}

bool Hero::landing(float platX, float platY, float platW, float platH, float dt)
{
    float trim = w * HERO_COLLISION_TRIM;

    float left = x - w * 0.5f + trim;
    float right = x + w * 0.5f - trim;
    float bottom = y + h * 0.5f;
    float nextBottom = bottom + vSpeed * dt;

    float pLeft = platX;
    float pRight = platX + platW;
    float pTop = platY;

    return (vSpeed >= 0 &&
            bottom <= pTop + EPSILON &&
            nextBottom >= pTop - EPSILON &&
            right > pLeft &&
            left < pRight);
}

void Hero::move(float dt, int windowWidth, float speed, float mouseX)
{
    if (dying)
    {
        playDeathAnimation(dt);
        return;
    }

    isMoving = false;

    float baseScale = isSmall ? 0.5f : 1.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    {
        x += speed * dt;
        facingDir = 1;
        isMoving = true;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    {
        x -= speed * dt;
        facingDir = -1;
        isMoving = true;
    }

    if (x < 0)
        x = windowWidth;
    if (x > windowWidth)
        x = 0;

    float scaleX = facingDir == 1 ? -baseScale : baseScale;
    sprite.setScale(scaleX, baseScale);

    updateAnimation(dt);
    sprite.setPosition(x, y);
}

void Hero::updateAnimation(float dt)
{
    if (jumping)
    {
        animTimer = 0.f;
        currentFrame = HERO_JUMP_FRAME;
        int lineIndex = currentFrame / frameCount;
        int frameIndexInLine = currentFrame % frameCount;

        sprite.setTextureRect({frameIndexInLine * frameWidth,
                               lineIndex * frameHeight,
                               frameWidth,
                               frameHeight});
        return;
    }

    if (flyingUp || !onPlatform)
    {
        animTimer = 0.f;
        currentFrame = 0;
        sprite.setTextureRect({0, 0, frameWidth, frameHeight});
        return;
    }

    if (!isMoving)
    {
        animTimer = 0.f;
        currentFrame = 0;
        sprite.setTextureRect({0, 0, frameWidth, frameHeight});
        return;
    }

    animTimer += dt;
    while (animTimer >= frameTime)
    {
        animTimer -= frameTime;
        currentFrame = (currentFrame + 1) % (frameCount * HERO_ANIM_LINES);
    }

    int lineIndex = currentFrame / frameCount;
    int frameIndexInLine = currentFrame % frameCount;

    sprite.setTextureRect({frameIndexInLine * frameWidth,
                           lineIndex * frameHeight,
                           frameWidth,
                           frameHeight});
}

void Hero::jump()
{
    vSpeed = -HERO_JUMP_SPEED;
    jumping = true;

    spinDir = facingDir;
    jumpRotation = 0.f;
}

void Hero::applyGravity(float dt)
{
    vSpeed += GRAVITY * dt;
    y += vSpeed * dt;

    if (flyingUp)
        jumpRotation = 0.f;

    if (jumping)
    {
        jumpRotation += spinDir * 360.f * jumpSpinSpeed * dt;
        sprite.setRotation(jumpRotation);

        if (vSpeed > 0.f)
        {
            jumping = false;
            sprite.setRotation(0.f);
        }
    }

    sprite.setPosition(x, y);
}

void Hero::draw(sf::RenderWindow &win)
{
    win.draw(sprite);
}

void Hero::moveBy(float dirX, float dirY, float speed, float dt)
{
    x += dirX * speed * dt;
    y += dirY * speed * dt;
    sprite.setPosition(x, y);
}

void Hero::updatePowerUp(float dt)
{
    if (!flyingUp)
        return;

    flyTimer += dt;
    vSpeed += flyAcceleration * dt;

    if (flyTimer >= flyDuration)
    {
        flyingUp = false;
        flyingJustEnded = true;
        invincible = false;
        flyTimer = 0.f;
        vSpeed = 0.f;
        sprite.setColor(sf::Color::White);
    }
}

void Hero::initShield()
{
    float radius = std::max(w, h) * HERO_SHIELD_RADIUS_MULTIPLIER;
    shield.setRadius(radius);
    shield.setOrigin(radius, radius);
    shield.setFillColor(sf::Color::Transparent);
    shield.setOutlineThickness(HERO_SHIELD_OUTLINE_THICKNESS);
    shield.setOutlineColor(HERO_SHIELD_COLOR);
}

void Hero::updateShield(float dt)
{
    if (!flyingUp)
        return;

    shieldPulse += dt * HERO_SHIELD_PULSE_SPEED;
    float scale = 1.f + std::sin(shieldPulse) * HERO_SHIELD_SCALE_AMPLITUDE;
    shield.setScale(scale, scale);

    shieldBlink += dt * HERO_SHIELD_PULSE_SPEED;
    float alpha = HERO_SHIELD_ALPHA_BASE + std::sin(shieldBlink) * HERO_SHIELD_ALPHA_AMPLITUDE;

    sf::Color c = shield.getOutlineColor();
    c.a = static_cast<sf::Uint8>(alpha);
    shield.setOutlineColor(c);

    shield.setPosition(x, y);
}

void Hero::drawShield(sf::RenderWindow &window)
{
    if (flyingUp)
        window.draw(shield);
}

void Hero::activateSmall()
{
    if (!isSmall)
    {
        isSmall = true;
        smallTimer = 0.f;
        originalScale = sprite.getScale();
        sprite.setScale(originalScale.x * HERO_SMALL_SCALE, originalScale.y * HERO_SMALL_SCALE);
        w *= HERO_SMALL_SCALE;
        h *= HERO_SMALL_SCALE;
        bulletSpeed = HERO_SMALL_BULLET_SPEED;
        bulletCoolDown = HERO_SMALL_BULLET_COOLDOWN;
    }
}

void Hero::updateSmall(float dt)
{
    if (!isSmall)
        return;

    smallTimer += dt;
    if (smallTimer >= smallDuration)
    {
        isSmall = false;
        bulletSpeed = 2200.f;
        bulletCoolDown = 0.2f;

        float oldH = h;
        w *= HERO_RESTORE_SCALE_MULTIPLIER;
        h *= HERO_RESTORE_SCALE_MULTIPLIER;
        float deltaH = h - oldH;
        y -= deltaH * 0.5f;

        sprite.setScale(originalScale);
        sprite.setPosition(x, y);

        smallTimer = 0.f;
    }
}
