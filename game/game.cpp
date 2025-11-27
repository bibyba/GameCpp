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

    sf::Sprite sBottom(resources.ground);
    sBottom.setScale(float(W) / resources.ground.getSize().x, 1.f);
    float bottomBaseY = H - resources.ground.getSize().y;
    float bottomHeight = sBottom.getGlobalBounds().height;

    Hero hero;
    hero.init(sf::Sprite(resources.hero), W, bottomBaseY);

    PlatformSystem platformSystem;
    platformSystem.create(sPlat, sMovingPlat, W, H);

    auto &plats = platformSystem.getAll();

    Score score(resources.font, W);
    sf::Text gameOverText = createGameOverText(resources.font, W, H);

    BulletSystem bulletSystem;
    sf::Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        sf::Event e;
        while (window.pollEvent(e))
            if (e.type == sf::Event::Closed)
                return 0;

        bool onPlat = false;
        float platformDX = 0.f;

        for (Platform &p : plats)
        {
            if (hero.landing(p.x, p.y, p.w, p.h, dt))
            {
                hero.vSpeed = 0.f;
                hero.y = p.y - hero.h * 0.5f;
                hero.sprite.setPosition(hero.x, hero.y);
                onPlat = true;

                if (p.moving)
                {
                    platformDX = p.dxFrame; // используем смещение за кадр
                }
            }
        }

        if (onPlat)
        {
            hero.x += platformDX; // теперь полностью синхронизировано с платформой
            hero.sprite.setPosition(hero.x, hero.y);
        }

        float bottomY = bottomBaseY + bottomOffset;

        if (hero.landing(0, bottomY, W, bottomHeight, dt) &&
            bottomY < H)
        {
            hero.vSpeed = 0.f;
            hero.y = bottomY - hero.h * 0.5f;
            hero.sprite.setPosition(hero.x, hero.y);
            onPlat = true;
        }

        hero.move(dt, W);

        if (onPlat && (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
                       sf::Keyboard::isKeyPressed(sf::Keyboard::W)))
        {
            hero.jump();
        }

        if (!onPlat)
            hero.applyGravity(dt);

        float shift = 0.f;
        if (hero.vSpeed < 0 && hero.y < cameraFollowY)
        {
            shift = -hero.vSpeed * dt;
            score.add(shift * 0.05f);

            hero.y = cameraFollowY;
            hero.sprite.setPosition(hero.x, hero.y);

            bottomOffset += shift;
            if (bottomOffset > bottomHeight)
                bottomOffset = bottomHeight;
        }

        // обновляем платформы каждый кадр
        platformSystem.update(shift, W, H, dt);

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

        window.display();
    }

    return 0;
}
