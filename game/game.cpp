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

    // Загружаем ресурсы
    GameResources resources;
    if (!resources.loadAll())
        return -1;

    float shootTimer = 0.f;
    float bottomOffset = 0.f;
    float cameraFollowY = H * CAMERA_FOLLOW_RATIO;

    // Фон
    sf::Sprite sBackground(resources.background);
    sBackground.setScale(float(W) / resources.background.getSize().x,
                         float(H) / resources.background.getSize().y);

    // Платформы
    sf::Sprite sPlat(resources.platform);
    sf::Sprite sMovingPlat(resources.movingPlatform);

    // Земля
    sf::Sprite sBottom(resources.ground);
    sBottom.setScale(float(W) / resources.ground.getSize().x, 1.f);
    float bottomBaseY = H - resources.ground.getSize().y;
    float bottomHeight = sBottom.getGlobalBounds().height;

    // Герой
    Hero hero;
    hero.init(sf::Sprite(resources.hero), W, bottomBaseY);

    // Система платформ
    PlatformSystem platformSystem;
    platformSystem.create(sPlat, sMovingPlat, W, H);
    auto &plats = platformSystem.getAll();

    // Счёт
    Score score(resources.font, W);
    sf::Text gameOverText = createGameOverText(resources.font, W, H);

    // Пули
    BulletSystem bulletSystem;

    sf::Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        // Обработка событий
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                return 0;
        }

        // Камера вверх (если герой прыгает)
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

        // 1️⃣ Обновляем платформы
        platformSystem.update(shift, W, H, dt);

        bool onPlat = false;

        // 2️⃣ Проверка столкновений с платформами
        for (Platform &p : plats)
        {
            if (hero.landing(p.x, p.y, p.w, p.h, dt))
            {
                hero.vSpeed = 0.f;
                hero.y = p.y - hero.h * 0.5f;

                // Если платформа движущаяся, компенсируем её смещение
                if (p.moving)
                    hero.x += p.dxFrame * 2;
                // hero.moveBy(500.f, 0.f, dt);

                hero.sprite.setPosition(hero.x, hero.y);
                onPlat = true;
                break; // нашли платформу — не проверяем остальные
            }
        }

        // 3️⃣ Проверка земли
        float bottomY = bottomBaseY + bottomOffset;
        if (!onPlat && hero.landing(0, bottomY, W, bottomHeight, dt) && bottomY < H)
        {
            hero.vSpeed = 0.f;
            hero.y = bottomY - hero.h * 0.5f;
            hero.sprite.setPosition(hero.x, hero.y);
            onPlat = true;
        }

        // 4️⃣ Движение героя по клавишам
        hero.move(dt, W, HERO_MOVE_SPEED);

        // 5️⃣ Прыжок
        if (onPlat && (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
                       sf::Keyboard::isKeyPressed(sf::Keyboard::W)))
        {
            hero.jump();
        }

        // 6️⃣ Гравитация, если герой не на платформе
        if (!onPlat)
            hero.applyGravity(dt);

        // 7️⃣ Стрельба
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

        // 8️⃣ Проверка падения
        if (hero.y + hero.h * 0.5f >= H)
        {
            window.clear();
            window.draw(gameOverText);
            window.display();
            sf::sleep(sf::seconds(1));
            return 0;
        }

        // 9️⃣ Рендер
        window.clear();
        window.draw(sBackground);

        // Земля
        sBottom.setTextureRect(sf::IntRect(
            0, 0,
            resources.ground.getSize().x,
            resources.ground.getSize().y - int(bottomOffset)));
        sBottom.setPosition(0, bottomBaseY + bottomOffset);
        window.draw(sBottom);

        // Платформы
        for (Platform &p : plats)
            window.draw(p.sprite);

        // Пули
        bulletSystem.draw(window);

        // Герой
        hero.draw(window);

        // Счёт
        score.draw(window);

        window.display();
    }

    return 0;
}
