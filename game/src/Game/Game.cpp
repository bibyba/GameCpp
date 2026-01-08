#include "Game.h"
#include "Constants.h"
#include <cmath>

Game::Game(sf::RenderWindow &win, GameResources &res)
    : window(win),
      resources(res),
      W(win.getSize().x),
      H(win.getSize().y),
      cameraFollowY(H * CAMERA_FOLLOW_RATIO),
      bg(resources.background),
      sBottom(resources.ground),
      cursorSprite(resources.cursor),
      score(resources.font, W),
      platforms(platformSystem.getPlatforms()),
      enemies(platformSystem.getEnemies())
{
    resources.menuMusic.stop();

    bg.setScale(
        float(W) / resources.background.getSize().x,
        float(H) / resources.background.getSize().y);

    bottomBaseY = H - resources.ground.getSize().y;
    sBottom.setScale(float(W) / resources.ground.getSize().x, 1.f);
    bottomHeight = sBottom.getGlobalBounds().height;

    cursorSprite.setOrigin(
        resources.cursor.getSize().x / 2.f,
        resources.cursor.getSize().y / 2.f);

    hero.init(resources, W, bottomBaseY);

    gameOver.init(resources.font, W, H);

    platformSystem.create(
        sf::Sprite(resources.platform),
        sf::Sprite(resources.movingPlatform),
        sf::Sprite(resources.icePlatform),
        sf::Sprite(resources.fakePlatform),
        sf::Sprite(resources.assistPlatform),
        W, H, resources);

    window.setMouseCursorVisible(false);
}

/*
int Game::run()
{
    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                return -1;
        }

        switch (currentState)
        {
        case GameState::WAITING_SCREEN:
            showStartScreen();
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::A) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::D))
            {
                currentState = GameState::PLAYING;
                resources.gameTrack1.play();
            }
            break;

        case GameState::PLAYING:
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
            {
                if (!spacePressed)
                {
                    currentState = GameState::WAITING_SCREEN;
                    spacePressed = true;
                    resources.gameTrack1.stop();
                    break;
                }
            }
            else
            {
                spacePressed = false;
            }

            update(dt);
            render(dt);

            if (!hero.isAlive)
                currentState = GameState::GAME_OVER;
            break;
        }

        case GameState::GAME_OVER:
            showGameOver();
            return score.get();
        }
    }
    return 0;
}
    */

int Game::run()
{
    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                return -1;
        }

        switch (currentState)
        {
        case GameState::WAITING_SCREEN:
            showStartScreen();
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::A) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::D))
            {
                currentState = GameState::PLAYING;
                if (!musicPaused)
                {
                    resources.gameTrack1.play(); // Запуск музыки, если она не была приостановлена
                }
                else
                {
                    resources.gameTrack1.play();                            // Продолжение музыки, если она была приостановлена
                    resources.gameTrack1.setPlayingOffset(musicPausedTime); // Устанавливаем точку возобновления
                    musicPaused = false;
                }
            }
            break;

        case GameState::PLAYING:
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
            {
                if (!spacePressed)
                {
                    currentState = GameState::WAITING_SCREEN;
                    spacePressed = true;
                    resources.gameTrack1.pause();                              // Приостановка музыки при паузе
                    musicPaused = true;                                        // Устанавливаем флаг паузы
                    musicPausedTime = resources.gameTrack1.getPlayingOffset(); // Запоминаем текущее время
                    break;
                }
            }
            else
            {
                spacePressed = false;
            }

            update(dt);
            render(dt);

            if (!hero.isAlive)
                currentState = GameState::GAME_OVER;
            break;
        }

        case GameState::GAME_OVER:
            showGameOver();
            return score.get();
        }
    }
    return 0;
}

void Game::update(float dt)
{
    float shift = CAMERA_RISE_SPEED * dt;
    hero.onPlatform = false;

    handleGroundCollision();
    handlePlatformCollision(dt);

    sf::Vector2f mouseWorld =
        window.mapPixelToCoords(sf::Mouse::getPosition(window));

    hero.move(dt, W, HERO_MOVE_SPEED, mouseWorld.x);
    hero.updatePowerUp(dt);
    hero.updateSmall(dt);

    handleCamera(dt, shift);
    handleAssistPlatform();

    bulletSystem.bluster = hero.isSmall;
    platformSystem.update(shift, W, H, dt, PLATFORM_MOVE_SPEED, resources);
    bulletSystem.update(dt, W, H);

    updateFakePlatforms(dt);
    updateEnemies(dt, shift);

    handleItemCollisions();
    handleHeroEnemyCollisions();
    handleBulletEnemyCollisions();
    handleShooting(dt);
    handleHeroMovement(dt);
    checkHeroFall();
    removeDeadEnemies();
}

void Game::render(float dt)
{
    window.clear();
    window.draw(bg);

    sBottom.setTextureRect(sf::IntRect(
        0, 0,
        resources.ground.getSize().x,
        resources.ground.getSize().y - int(bottomOffset)));
    sBottom.setPosition(0, bottomBaseY + bottomOffset);
    window.draw(sBottom);

    for (auto &p : platforms)
        window.draw(p.sprite);

    for (auto &item : platformSystem.getItems())
        window.draw(item.sprite);

    bulletSystem.draw(window);

    hero.updateShield(dt);
    hero.drawShield(window);
    hero.draw(window);

    score.draw(window);
    floatingTextManager.updateAndDraw(window, dt);

    for (auto &e : enemies)
        e->draw(window);

    cursorSprite.setPosition(
        window.mapPixelToCoords(sf::Mouse::getPosition(window)));
    window.draw(cursorSprite);

    window.display();
}

/*
void Game::showStartScreen()
{
    window.clear();
    window.draw(bg);

    sBottom.setTextureRect(sf::IntRect(
        0, 0,
        sBottom.getTexture()->getSize().x,
        sBottom.getTexture()->getSize().y - int(bottomOffset)));
    sBottom.setPosition(0, bottomBaseY + bottomOffset);
    window.draw(sBottom);

    for (auto &p : platforms)
        window.draw(p.sprite);

    for (auto &item : platformSystem.getItems())
        window.draw(item.sprite);

    for (auto &e : enemies)
        e->draw(window);

    hero.draw(window);

    sf::Text t("Press key to play", resources.font, 40);
    t.setFillColor(sf::Color(255, 165, 0));
    t.setPosition(
        W / 2.f - t.getLocalBounds().width / 2.f,
        H / 2.f - t.getLocalBounds().height / 2.f);
    window.draw(t);

    window.display();
}
    */

void Game::showStartScreen()
{
    window.clear();
    window.draw(bg);

    sBottom.setTextureRect(sf::IntRect(
        0, 0,
        sBottom.getTexture()->getSize().x,
        sBottom.getTexture()->getSize().y - int(bottomOffset)));
    sBottom.setPosition(0, bottomBaseY + bottomOffset);
    window.draw(sBottom);

    for (auto &p : platforms)
        window.draw(p.sprite);

    for (auto &item : platformSystem.getItems())
        window.draw(item.sprite);

    for (auto &e : enemies)
        e->draw(window);

    hero.draw(window);

    sf::Text t("Press key to play", resources.font, 40);
    t.setFillColor(sf::Color(255, 165, 0));
    t.setPosition(
        W / 2.f - t.getLocalBounds().width / 2.f,
        H / 2.f - t.getLocalBounds().height / 2.f);
    window.draw(t);

    window.display();
}

void Game::showGameOver()
{
    resources.gameTrack1.stop();
    gameOver.show(window);
    sf::sleep(sf::seconds(2));
}

void Game::handlePlatformCollision(float dt)
{
    for (auto &p : platforms)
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
                    floatingTextManager.add(
                        "+100", resources.font, 30,
                        {p.x + p.w / 2.f, p.y},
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
                hero.platformSpeedX =
                    PLATFORM_MOVE_SPEED * p.directionX * 1.5f;
            else
                hero.platformSpeedX = 0.f;

            hero.sprite.setPosition(hero.x, hero.y);
            break;
        }
    }
}

void Game::handleGroundCollision()
{
    float bottomY = bottomBaseY + bottomOffset;
    if (!hero.onPlatform &&
        hero.landing(0, bottomY, W, bottomHeight, 0.f))
    {
        hero.vSpeed = 0.f;
        hero.y = bottomY - hero.h * 0.5f;
        hero.onPlatform = true;
        hero.platformSpeedX = 0.f;
        hero.sprite.setPosition(hero.x, hero.y);
    }
}

void Game::handleCamera(float dt, float &shift)
{
    if (hero.vSpeed < 0 && hero.y < cameraFollowY)
    {
        float heroShift = -hero.vSpeed * dt;
        shift = std::max(shift, heroShift);
        score.add(heroShift * 0.05f);

        hero.y = cameraFollowY;
        hero.sprite.setPosition(hero.x, hero.y);

        bottomOffset += heroShift;
    }
    else
    {
        score.add(shift * 0.05f);
        bottomOffset += shift;
    }

    if (bottomOffset > bottomHeight)
        bottomOffset = bottomHeight;
}

void Game::handleShooting(float dt)
{
    shootTimer += dt;

    if (sf::Mouse::isButtonPressed(sf::Mouse::Left) &&
        shootTimer >= hero.bulletCoolDown)
    {
        sf::Vector2f m =
            window.mapPixelToCoords(sf::Mouse::getPosition(window));
        resources.gameShotSound.play();

        sf::Vector2f dir{m.x - hero.x, m.y - hero.y};
        float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
        if (len != 0)
        {
            dir.x /= len;
            dir.y /= len;
        }

        bulletSystem.shoot(hero.x, hero.y, dir, hero.bulletSpeed);
        shootTimer = 0.f;
    }
}

void Game::handleHeroMovement(float dt)
{
    if (hero.onPlatform)
    {
        hero.x += hero.platformSpeedX * dt;
        hero.sprite.setPosition(hero.x, hero.y);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        {
            hero.jump();
            resources.gameJumpSound.play();
        }
    }
    else
    {
        hero.applyGravity(dt);
    }
}

void Game::handleItemCollisions()
{
    auto &items = platformSystem.getItems();

    for (size_t i = 0; i < items.size();)
    {
        if (hero.sprite.getGlobalBounds()
                .intersects(items[i].sprite.getGlobalBounds()))
        {
            resources.gameItemSound.play();

            switch (items[i].type)
            {
            case ItemType::Fly:
                hero.activateFlyPowerUp(
                    floatingTextManager, resources);
                break;
            case ItemType::Small:
                hero.activateSmall();
                break;
            case ItemType::Score:
                score.add(100);
                floatingTextManager.add(
                    "+100", resources.font, 30,
                    {hero.x, hero.y - 50},
                    1.f, 50.f, sf::Color::Yellow);
                break;
            }
            items.erase(items.begin() + i);
        }
        else
            ++i;
    }
}

void Game::handleHeroEnemyCollisions()
{
    for (auto &e : enemies)
    {
        if (!hero.invincible &&
            hero.isAlive &&
            e->isAlive() &&
            !e->isDying() &&
            hero.sprite.getGlobalBounds()
                .intersects(e->getSprite().getGlobalBounds()))
        {
            hero.die(resources);
            break;
        }
    }
}

void Game::handleBulletEnemyCollisions()
{
    auto &bullets = bulletSystem.getBullets();

    for (size_t i = 0; i < bullets.size();)
    {
        bool erased = false;

        for (auto &e : enemies)
        {
            if (e->collidesWith(bullets[i].shape))
            {
                e->die();
                resources.gameEnemyDieSound.play();
                score.add(50);

                floatingTextManager.add(
                    "+50", resources.font, 30,
                    e->getSprite().getPosition(),
                    1.f, 50.f, sf::Color(255, 165, 0));

                bullets.erase(bullets.begin() + i);
                erased = true;
                break;
            }
        }

        if (!erased)
            ++i;
    }
}

void Game::handleAssistPlatform()
{
    if (hero.flyingJustEnded)
    {
        auto size = platformSystem.getPlatformSize();

        platformSystem.createPlatform(
            hero.x - size.x * 0.5f,
            hero.y + hero.h * 0.5f + 5.f,
            PlatformSystem::Assist,
            W);

        hero.flyingJustEnded = false;
    }
}

void Game::checkHeroFall()
{
    if (hero.y + hero.h * 0.5f >= H)
        hero.die(resources);
}

void Game::updateEnemies(float dt, float shift)
{
    for (auto &e : enemies)
        e->update(dt, shift, W, H);
}

void Game::removeDeadEnemies()
{
    for (size_t i = 0; i < enemies.size();)
    {
        if (!enemies[i]->isAlive())
            enemies.erase(enemies.begin() + i);
        else
            ++i;
    }
}

void Game::updateFakePlatforms(float dt)
{
    for (auto &p : platforms)
        p.updateFakeAnimation(dt);
}