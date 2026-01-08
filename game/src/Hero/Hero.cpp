#include "Hero.h"
#include "Constants.h"
#include <cmath>
#include "GameResources.h"

void Hero::init(const GameResources &resources,
                int windowWidth,
                float bottomY)
{
    heroTexture = resources.hero;

    frameCount = 10;
    int totalLines = 2;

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
            40,
            sf::Vector2f(x, y - 50),
            2.f,
            80.f,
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
        currentFrame = 2;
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
        currentFrame = (currentFrame + 1) % (frameCount * 2);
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
    float radius = std::max(w, h) * 0.7f;
    shield.setRadius(radius);
    shield.setOrigin(radius, radius);
    shield.setFillColor(sf::Color::Transparent);
    shield.setOutlineThickness(3.f);
    shield.setOutlineColor(sf::Color(0, 200, 255, 180));
}

void Hero::updateShield(float dt)
{
    if (!flyingUp)
        return;

    shieldPulse += dt * 6.f;
    float scale = 1.f + std::sin(shieldPulse) * 0.1f;
    shield.setScale(scale, scale);

    shieldBlink += dt * 6.f;
    float alpha = 100.f + std::sin(shieldBlink) * 70.f;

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
        sprite.setScale(originalScale.x * 0.5f, originalScale.y * 0.5f);
        w *= 0.5f;
        h *= 0.5f;
        bulletSpeed = 5000.f;
        bulletCoolDown = 0.01f;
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
        w *= 2.f;
        h *= 2.f;
        float deltaH = h - oldH;
        y -= deltaH * 0.5f;

        sprite.setScale(originalScale);
        sprite.setPosition(x, y);

        smallTimer = 0.f;
    }
}
