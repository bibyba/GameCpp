#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <vector>
#include <cstdlib>

#include "Constants.h"
#include "Game.h"
#include "GameResources.h"
#include "Hero.h"
#include "Platform.h"
#include "PlatformSystem.h"
#include "Score.h"
#include "BulletSystem.h"
#include "UIHelpers.h"
#include "FloatingTextManager.h"
#include "StartScreen.h"

int runGame(sf::RenderWindow &window)
{
    const int W = window.getSize().x;
    const int H = window.getSize().y;

    GameResources resources;
    if (!resources.loadAll())
        return -1;

    float shootTimer = 0.f;
    float bottomOffset = 0.f;
    float cameraFollowY = H * CAMERA_FOLLOW_RATIO;

    sf::Sprite sBackground(resources.background);
    sBackground.setScale(float(W) / resources.background.getSize().x,
                         float(H) / resources.background.getSize().y);

    sf::Sprite sPlat(resources.platform);
    sf::Sprite sMovingPlat(resources.movingPlatform);
    sf::Sprite sIcePlat(resources.icePlatform);
    sf::Sprite sFakePlat(resources.fakePlatform);

    sf::Sprite sBottom(resources.ground);
    sBottom.setScale(float(W) / resources.ground.getSize().x, 1.f);
    float bottomBaseY = H - resources.ground.getSize().y;
    float bottomHeight = sBottom.getGlobalBounds().height;

    Hero hero;
    hero.init(sf::Sprite(resources.hero), W, bottomBaseY);

    PlatformSystem platformSystem;
    platformSystem.create(sPlat, sMovingPlat, sIcePlat, sFakePlat, W, H);
    auto &plats = platformSystem.getAll();

    Score score(resources.font, W);
    sf::Text gameOverText = createGameOverText(resources.font, W, H);

    BulletSystem bulletSystem;

    sf::Clock clock;
    FloatingTextManager floatingTextManager;

    bool gameStarted = false;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                return 0;

            if (!gameStarted &&
                (sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
                 sf::Keyboard::isKeyPressed(sf::Keyboard::Up)))
            {
                gameStarted = true;
            }
        }

        if (!gameStarted)
        {
            showStartScreen(window, hero, sBackground, sBottom, bottomBaseY, bottomOffset, plats, resources.font, W, H);
            continue;
        }

        float shift = CAMERA_RISE_SPEED * dt;
        int multiplier = score.get() / 500 + 1;
        multiplier = std::min(multiplier, 5);
        shift *= multiplier;

        if (hero.vSpeed < 0 && hero.y < cameraFollowY)
        {
            float heroShift = -hero.vSpeed * dt;
            shift = std::max(shift, heroShift);
            score.add(heroShift * 0.05f);

            hero.y = cameraFollowY;
            hero.sprite.setPosition(hero.x, hero.y);

            bottomOffset += heroShift;
            if (bottomOffset > bottomHeight)
                bottomOffset = bottomHeight;
        }
        else
        {
            score.add(shift * 0.05f);
            bottomOffset += shift;
            if (bottomOffset > bottomHeight)
                bottomOffset = bottomHeight;
        }

        platformSystem.update(shift, W, H, dt, PLATFORM_MOVE_SPEED);

        for (Platform &p : plats)
            p.updateFakeAnimation(dt);

        hero.onPlatform = false;

        for (Platform &p : plats)
        {
            if (hero.landing(p.x, p.y, p.w, p.h, dt))
            {
                if (p.fake)
                {
                    if (!p.breaking)
                    {
                        p.breaking = true;
                        p.fakeFrame = 1;
                        p.breakTimer = 0.f;
                        floatingTextManager.add("+100", resources.font, 30,
                                                sf::Vector2f(p.x + p.w / 2.f, p.y),
                                                1.f, 50.f, sf::Color(255, 165, 0));
                        score.add(100);
                    }
                    continue;
                }
                hero.vSpeed = 0.f;
                hero.y = p.y - hero.h * 0.5f;
                hero.onPlatform = true;
                if (p.moving)
                    hero.platformSpeedX = p.dx * p.directionX;
                else if (p.ice)
                    hero.platformSpeedX = PLATFORM_MOVE_SPEED * p.directionX * 1.5;
                else
                    hero.platformSpeedX = 0.f;

                hero.sprite.setPosition(hero.x, hero.y);
                break;
            }
        }

        float bottomY = bottomBaseY + bottomOffset;
        if (!hero.onPlatform && hero.landing(0, bottomY, W, bottomHeight, dt) && bottomY < H)
        {
            hero.vSpeed = 0.f;
            hero.y = bottomY - hero.h * 0.5f;
            hero.onPlatform = true;
            hero.platformSpeedX = 0.f;
            hero.sprite.setPosition(hero.x, hero.y);
        }

        hero.move(dt, W, HERO_MOVE_SPEED);

        if (hero.onPlatform)
        {
            hero.x += hero.platformSpeedX * dt;
            hero.sprite.setPosition(hero.x, hero.y);
        }

        if (hero.onPlatform && (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
                                sf::Keyboard::isKeyPressed(sf::Keyboard::W)))
        {
            hero.jump();
        }

        if (!hero.onPlatform)
            hero.applyGravity(dt);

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

            bulletSystem.shoot(hero.x, hero.y, dir);
            shootTimer = 0.f;
        }

        bulletSystem.update(dt, W, H);

        if (hero.y + hero.h * 0.5f >= H)
        {
            window.clear();
            window.draw(gameOverText);
            window.display();
            sf::sleep(sf::seconds(1));
            return 0;
        }

        window.clear();
        window.draw(sBackground);

        sBottom.setTextureRect(sf::IntRect(
            0, 0,
            resources.ground.getSize().x,
            resources.ground.getSize().y - int(bottomOffset)));
        sBottom.setPosition(0, bottomBaseY + bottomOffset);
        window.draw(sBottom);

        for (Platform &p : plats)
            window.draw(p.sprite);

        bulletSystem.draw(window);
        hero.draw(window);
        score.draw(window);
        floatingTextManager.updateAndDraw(window, dt);
        window.display();
    }

    return 0;
}