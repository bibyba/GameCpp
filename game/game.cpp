/*
1.  с другой стороны
2. вверх
3.  делать классы для платформ, предметов, врагов
4. На экране
5. Как правильно разбить проект по файлам?
*/

#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>
#include <limits>
#include "game.h"

struct point
{
    float x, y;
};

struct Bullet
{
    sf::CircleShape shape;
    float speed; // скорость пули
};

// Создание новой пули из позиции героя
Bullet createBullet(float heroX, float heroY)
{
    Bullet b;
    b.shape = sf::CircleShape(8.f); // радиус пули 5 пикселей
    b.shape.setFillColor(sf::Color::Red);
    b.shape.setOrigin(8.f, 8.f); // чтобы позиция была в центре пули
    b.shape.setPosition(heroX, heroY);
    b.speed = 1000.f; // скорость вверх
    return b;
}

// Обновление позиции пули
void updateBullets(std::vector<Bullet> &bullets, float deltaTime)
{
    for (size_t i = 0; i < bullets.size();)
    {
        bullets[i].shape.move(0, -bullets[i].speed * deltaTime); // движение вверх

        // удаление пули, если она вышла за верх экрана
        if (bullets[i].shape.getPosition().y < 0)
        {
            bullets.erase(bullets.begin() + i);
        }
        else
        {
            ++i;
        }
    }
}

// Отрисовка пуль
void drawBullets(sf::RenderWindow &window, const std::vector<Bullet> &bullets)
{
    for (const auto &b : bullets)
        window.draw(b.shape);
}

void createPlatforms(point plat[], int count,
                     unsigned windowWidth, unsigned windowHeight,
                     float platWidth, float platHeight)
{
    int minGap = 100;
    int maxGap = 190;

    int firstPlatformY = windowHeight - 200;

    for (int i = 0; i < count; i++)
    {
        plat[i].x = std::rand() % static_cast<int>(windowWidth - platWidth);
        plat[i].y = firstPlatformY;

        int gap = minGap + std::rand() % (maxGap - minGap + 1);
        firstPlatformY -= gap;

        if (firstPlatformY < 0)
            firstPlatformY = 0;
    }
}

void updatePlatforms(point plat[], int count,
                     float platWidth, float platHeight,
                     unsigned windowWidth, unsigned windowHeight,
                     float cameraShift)
{
    for (int i = 0; i < count; i++)
    {
        plat[i].y += cameraShift;

        if (plat[i].y > windowHeight)
        {
            plat[i].y = -platHeight;
            plat[i].x = std::rand() % int(windowWidth - platWidth);
        }
    }
}

sf::Sprite createBottomPlatform(const sf::Texture &ground,
                                unsigned windowWidth, unsigned windowHeight,
                                float &bottomHeight)
{
    sf::Sprite sBottomPlat(ground);

    float scaleX = static_cast<float>(windowWidth) / ground.getSize().x;
    float scaleY = 1.0f;

    sBottomPlat.setScale(scaleX, scaleY);
    sBottomPlat.setPosition(0, windowHeight - ground.getSize().y);

    bottomHeight = sBottomPlat.getGlobalBounds().height;

    return sBottomPlat;
}

bool isOnPlatform(
    float herroX, float herroY,
    float heroWidth, float heroHeight,
    float platX, float platY,
    float platWidth, float platHeight,
    float dy, float deltaTime)
{
    const float EPS = 5.f;

    float trim = heroWidth * 0.2f;

    float heroLeft = herroX - heroWidth / 2.f + trim;
    float heroRight = herroX + heroWidth / 2.f - trim;
    float heroBottom = herroY + heroHeight / 2.f;

    float nextHeroBottom = heroBottom + dy * deltaTime;

    float platLeft = platX;
    float platRight = platX + platWidth;
    float platTop = platY;

    return (dy > 0 &&
            heroBottom <= platTop + EPS &&
            nextHeroBottom >= platTop - EPS &&
            heroRight > platLeft &&
            heroLeft < platRight);
}

void moveHero(float &herroX, float &dy, bool onPlatform,
              float deltaTime, sf::Sprite &sPers,
              float moveSpeed, float jumpSpeed)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
    {
        sPers.setScale(-1.f, 1.f);
        herroX += moveSpeed * deltaTime;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
    {
        sPers.setScale(1.f, 1.f);
        herroX -= moveSpeed * deltaTime;
    }

    if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) && onPlatform)
    {
        dy = -jumpSpeed;
    }

    sPers.setPosition(herroX, sPers.getPosition().y);
}

sf::Text createGameOverText(const sf::Font &font,
                            unsigned windowWidth, unsigned windowHeight)
{
    sf::Text text;
    text.setFont(font);
    text.setString("GAME OVER");
    text.setCharacterSize(60);
    text.setFillColor(sf::Color::Red);
    text.setStyle(sf::Text::Bold);

    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.f,
                   bounds.top + bounds.height / 2.f);
    text.setPosition(windowWidth / 2.f, windowHeight / 2.f);

    return text;
}

int runGame(sf::RenderWindow &window)
{
    unsigned WINDOW_WIDTH = window.getSize().x;
    unsigned WINDOW_HEIGHT = window.getSize().y;

    constexpr float MOVE_SPEED = 400.f;
    constexpr float JUMP_SPEED = 1200.f;
    constexpr int PLATFORM_COUNT = 5;
    constexpr float GRAVITY = 1000.f;

    float cameraFollowHeight = WINDOW_HEIGHT / 4;
    float dx = 0.f;
    float dy = 0.f;
    float bottomHeight = 0;
    float bottomOffset = 0;

    sf::Font font;
    if (!font.loadFromFile("C:/CppCourse/game/game/fonts/RobotoMono-VariableFont_wght.ttf"))
    {
        std::cerr << "cant load font!" << std::endl;
        return -1;
    }

    sf::Texture background, ground, platform, hero;

    background.loadFromFile("C:/CppCourse/game/game/images/background.png");
    ground.loadFromFile("C:/CppCourse/game/game/images/ground.png");
    platform.loadFromFile("C:/CppCourse/game/game/images/platform.png");
    hero.loadFromFile("C:/CppCourse/game/game/images/hero.png");

    sf::Sprite sBackground(background), sPlat(platform), sPers(hero);

    sBackground.setScale(
        float(WINDOW_WIDTH) / background.getSize().x,
        float(WINDOW_HEIGHT) / background.getSize().y);

    float platWidth = sPlat.getGlobalBounds().width;
    float platHeight = sPlat.getGlobalBounds().height;

    point plat[PLATFORM_COUNT];
    createPlatforms(plat, PLATFORM_COUNT,
                    WINDOW_WIDTH, WINDOW_HEIGHT,
                    platWidth, platHeight);

    sf::Sprite sBottomPlat = createBottomPlatform(
        ground, WINDOW_WIDTH, WINDOW_HEIGHT, bottomHeight);

    float heroWidth = sPers.getGlobalBounds().width;
    float heroHeight = sPers.getGlobalBounds().height;

    sPers.setOrigin(heroWidth / 2.f, heroHeight / 2.f);

    float herroX = WINDOW_WIDTH / 2.f;
    float herroY = sBottomPlat.getPosition().y - heroHeight / 2.f;

    float bottomPlatHeight = sBottomPlat.getGlobalBounds().height;

    sf::Text gameOverText = createGameOverText(font, WINDOW_WIDTH, WINDOW_HEIGHT);
    sf::Clock clock;

    std::vector<Bullet> bullets;
    float shootCooldown = 0.3f; // секунда между выстрелами
    float shootTimer = 0.f;

    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();
        sf::Event e;

        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                return 0;
        }

        bool onPlatform = false;

        for (int i = 0; i < PLATFORM_COUNT; i++)
        {
            if (isOnPlatform(herroX, herroY,
                             heroWidth, heroHeight,
                             plat[i].x, plat[i].y,
                             platWidth, platHeight, dy, deltaTime))
            {
                dy = 0;
                herroY = plat[i].y - heroHeight / 2.f;
                onPlatform = true;
            }
        }

        float bottomPlatTop = WINDOW_HEIGHT - bottomHeight + bottomOffset;

        if (isOnPlatform(herroX, herroY,
                         heroWidth, heroHeight,
                         0.f, bottomPlatTop,
                         float(WINDOW_WIDTH), bottomPlatHeight, dy, deltaTime) &&
            bottomPlatTop < WINDOW_HEIGHT)
        {
            dy = 0;
            herroY = bottomPlatTop - heroHeight / 2.f;
            onPlatform = true;
        }

        moveHero(herroX, dy, onPlatform, deltaTime, sPers, MOVE_SPEED, JUMP_SPEED);

        if (!onPlatform)
        {
            dy += GRAVITY * deltaTime;
        }

        herroY += dy * deltaTime;
        if (dy < 0 && herroY < cameraFollowHeight)
        {
            float cameraShift = -dy * deltaTime;
            herroY = cameraFollowHeight;
            bottomOffset += cameraShift;
            if (bottomOffset > bottomHeight)
                bottomOffset = bottomHeight;

            updatePlatforms(plat, PLATFORM_COUNT,
                            platWidth, platHeight,
                            WINDOW_WIDTH, WINDOW_HEIGHT,
                            cameraShift);
        }

        shootTimer += deltaTime;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && shootTimer >= shootCooldown)
        {
            bullets.push_back(createBullet(herroX, herroY - heroHeight / 2.f));
            shootTimer = 0.f;
        }

        // Обновление пуль
        updateBullets(bullets, deltaTime);

        if (herroY + heroHeight / 2.f >= WINDOW_HEIGHT)
        {
            window.clear();
            window.draw(gameOverText);
            window.display();
            sf::sleep(sf::seconds(1));
            return 0;
        }

        sPers.setPosition(herroX, herroY);

        window.clear();
        window.draw(sBackground);

        // обрезание нижней платформы
        sBottomPlat.setTextureRect(sf::IntRect(
            0, 0,
            ground.getSize().x,
            ground.getSize().y - int(bottomOffset)));
        sBottomPlat.setPosition(0, WINDOW_HEIGHT - ground.getSize().y + bottomOffset);
        window.draw(sBottomPlat);

        for (int i = 0; i < PLATFORM_COUNT; i++)
        {
            sPlat.setPosition(float(plat[i].x), float(plat[i].y));
            window.draw(sPlat);
        }

        drawBullets(window, bullets);

        window.draw(sPers);
        window.display();
    }

    return 0;
}
