#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <vector>
#include <cstdlib>

#include "Constants.h"
#include "Game.h"
#include "GameResources.h"
#include "Hero.h"

// ===============================================================
// ========================= STRUCTURES ==========================
// ===============================================================

struct point
{
    float x, y;
};

struct bullet
{
    sf::CircleShape shape;
    float speed;
    sf::Vector2f dir;
};

// ===============================================================
// ======================== BULLET SYSTEM ========================
// ===============================================================

bullet createBullet(float x, float y, sf::Vector2f dir)
{
    bullet b;
    b.shape = sf::CircleShape(BULLET_RADIUS);
    b.shape.setFillColor(sf::Color::Black);
    b.shape.setOrigin(BULLET_RADIUS, BULLET_RADIUS);
    b.shape.setPosition(x, y);

    b.speed = BULLET_SPEED;
    b.dir = dir;

    return b;
}

sf::Vector2f snapDirection(sf::Vector2f dir)
{
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len != 0)
    {
        dir.x /= len;
        dir.y /= len;
    }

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

void updateBullets(std::vector<bullet> &bullets, float dt, int W, int H)
{
    for (size_t i = 0; i < bullets.size();)
    {
        bullets[i].shape.move(bullets[i].dir * bullets[i].speed * dt);

        auto p = bullets[i].shape.getPosition();
        if (p.x < 0 || p.x > W || p.y < 0 || p.y > H)
            bullets.erase(bullets.begin() + i);
        else
            ++i;
    }
}

void drawBullets(sf::RenderWindow &win, const std::vector<bullet> &bullets)
{
    for (auto &b : bullets)
        win.draw(b.shape);
}

// ===============================================================
// ======================= PLATFORM SYSTEM =======================
// ===============================================================

void createPlatforms(point plat[], int W, int H, float pW, float pH)
{
    int y = H - PLATFORM_START_OFFSET_Y;

    for (int i = 0; i < PLATFORM_COUNT; i++)
    {
        plat[i].x = std::rand() % int(W - pW);
        plat[i].y = y;

        int gap = PLATFORM_MIN_GAP + std::rand() % (PLATFORM_MAX_GAP - PLATFORM_MIN_GAP + 1);
        y -= gap;

        if (y < 0)
            y = 0;
    }
}

void updatePlatforms(point plat[], float pW, float pH, int W, int H, float shift)
{
    for (int i = 0; i < PLATFORM_COUNT; i++)
    {
        plat[i].y += shift;

        if (plat[i].y > H)
        {
            plat[i].y = -pH;
            plat[i].x = std::rand() % int(W - pW);
        }
    }
}

// ===============================================================
// ======================== SCORE / UI ===========================
// ===============================================================

sf::Text createScoreText(const sf::Font &font, int W)
{
    sf::Text t;
    t.setFont(font);
    t.setCharacterSize(SCORE_TEXT_SIZE);
    t.setFillColor(SCORE_TEXT_COLOR);
    t.setStyle(sf::Text::Bold);
    t.setPosition(W - SCORE_TEXT_OFFSET_X, SCORE_TEXT_OFFSET_Y);
    return t;
}

void updateScoreText(sf::Text &t, float score)
{
    t.setString("Score: " + std::to_string(int(score)));
}

sf::Text createGameOverText(const sf::Font &font, int W, int H)
{
    sf::Text t;
    t.setFont(font);
    t.setString("GAME OVER");
    t.setCharacterSize(GAME_OVER_TEXT_SIZE);
    t.setFillColor(GAME_OVER_TEXT_COLOR);
    t.setStyle(sf::Text::Bold);

    auto b = t.getLocalBounds();
    t.setOrigin(b.left + b.width * 0.5f, b.top + b.height * 0.5f);
    t.setPosition(W * 0.5f, H * 0.5f);

    return t;
}

// ===============================================================
// =========================== RUN GAME ==========================
// ===============================================================

int runGame(sf::RenderWindow &window)
{
    const int W = window.getSize().x;
    const int H = window.getSize().y;

    GameResources res;
    if (!res.loadAll())
        return -1;

    float score = 0.f;
    float shootTimer = 0.f;
    float bottomOffset = 0.f;
    float cameraFollowY = H * CAMERA_FOLLOW_RATIO;

    // Background
    sf::Sprite sBackground(res.background);
    sBackground.setScale(float(W) / res.background.getSize().x,
                         float(H) / res.background.getSize().y);

    // Platform sprite
    sf::Sprite sPlat(res.platform);
    float pW = sPlat.getGlobalBounds().width;
    float pH = sPlat.getGlobalBounds().height;

    // Bottom platform
    sf::Sprite sBottom(res.ground);
    sBottom.setScale(float(W) / res.ground.getSize().x, 1.f);
    float bottomBaseY = H - res.ground.getSize().y;
    float bottomHeight = sBottom.getGlobalBounds().height;

    // Hero
    Hero hero;
    hero.init(sf::Sprite(res.hero), W, bottomBaseY);

    // Platforms
    point plat[PLATFORM_COUNT];
    createPlatforms(plat, W, H, pW, pH);

    // UI
    sf::Text scoreText = createScoreText(res.font, W);
    sf::Text gameOverText = createGameOverText(res.font, W, H);

    std::vector<bullet> bullets;
    sf::Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        sf::Event e;
        while (window.pollEvent(e))
            if (e.type == sf::Event::Closed)
                return 0;

        bool onPlat = false;

        // Landing on platforms
        for (int i = 0; i < PLATFORM_COUNT; i++)
        {
            if (hero.landing(plat[i].x, plat[i].y, pW, pH, dt))
            {
                hero.vSpeed = 0.f;
                hero.y = plat[i].y - hero.h * 0.5f;
                hero.sprite.setPosition(hero.x, hero.y);
                onPlat = true;
            }
        }

        // Landing on bottom ground
        float bottomY = bottomBaseY + bottomOffset;

        if (hero.landing(0, bottomY, W, bottomHeight, dt) &&
            bottomY < H)
        {
            hero.vSpeed = 0.f;
            hero.y = bottomY - hero.h * 0.5f;
            hero.sprite.setPosition(hero.x, hero.y);
            onPlat = true;
        }

        // Move left/right
        hero.move(dt, W);

        // Jump
        if (onPlat && (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
                       sf::Keyboard::isKeyPressed(sf::Keyboard::W)))
        {
            hero.jump();
        }

        // Gravity
        if (!onPlat)
            hero.applyGravity(dt);

        // Camera follows upward
        if (hero.vSpeed < 0 && hero.y < cameraFollowY)
        {
            float shift = -hero.vSpeed * dt;
            score += shift * 0.05f;

            hero.y = cameraFollowY;
            hero.sprite.setPosition(hero.x, hero.y);

            bottomOffset += shift;
            if (bottomOffset > bottomHeight)
                bottomOffset = bottomHeight;

            updatePlatforms(plat, pW, pH, W, H, shift);
        }

        // Shooting
        shootTimer += dt;
        if (sf::Mouse::isButtonPressed(sf::Mouse::Left) &&
            shootTimer >= BULLET_SHOOT_COOLDOWN)
        {
            sf::Vector2f m = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            sf::Vector2f dir = {m.x - hero.x, m.y - hero.y};

            float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
            if (len != 0)
            {
                dir.x /= len;
                dir.y /= len;
            }

            dir = snapDirection(dir);

            bullets.push_back(createBullet(hero.x, hero.y, dir));
            shootTimer = 0.f;
        }

        updateBullets(bullets, dt, W, H);

        // Death check
        if (hero.y + hero.h * 0.5f >= H)
        {
            window.clear();
            window.draw(gameOverText);
            window.display();
            sf::sleep(sf::seconds(1));
            return 0;
        }

        // ================================================
        // DRAW
        // ================================================

        window.clear();
        window.draw(sBackground);

        // Bottom ground
        sBottom.setTextureRect(sf::IntRect(
            0, 0,
            res.ground.getSize().x,
            res.ground.getSize().y - int(bottomOffset)));

        sBottom.setPosition(0, bottomBaseY + bottomOffset);
        window.draw(sBottom);

        // Platforms
        for (int i = 0; i < PLATFORM_COUNT; i++)
        {
            sPlat.setPosition(plat[i].x, plat[i].y);
            window.draw(sPlat);
        }

        drawBullets(window, bullets);
        hero.draw(window);

        updateScoreText(scoreText, score);
        window.draw(scoreText);

        window.display();
    }

    return 0;
}
