#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>
#include <limits>
#include <cmath>
#include "game.h"

struct point
{
    float x, y;
};

struct Bullet
{
    sf::CircleShape shape;
    float speed;
    sf::Vector2f dir;
};

sf::Text createScoreText(const sf::Font &font, unsigned windowWidth)
{
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(25);
    scoreText.setFillColor(sf::Color(255, 165, 0));
    scoreText.setStyle(sf::Text::Bold);
    scoreText.setPosition(windowWidth - 200.f, 20.f);
    return scoreText;
}

void addScore(float &score, float amount)
{
    score += amount;
}

void updateScoreText(sf::Text &scoreText, float score)
{
    scoreText.setString("Score: " + std::to_string(int(score)));
}

Bullet createBullet(float heroX, float heroY, sf::Vector2f direction)
{
    Bullet b;
    b.shape = sf::CircleShape(10.f);
    b.shape.setFillColor(sf::Color::Black);
    b.shape.setOrigin(10.f, 10.f);
    b.shape.setPosition(heroX, heroY);
    b.speed = 3000.f;
    b.dir = direction;
    return b;
}

void updateBullets(std::vector<Bullet> &bullets, float deltaTime)
{
    for (size_t i = 0; i < bullets.size();)
    {
        bullets[i].shape.move(bullets[i].dir.x * bullets[i].speed * deltaTime,
                              bullets[i].dir.y * bullets[i].speed * deltaTime);

        sf::Vector2f pos = bullets[i].shape.getPosition();
        if (pos.y < 0 || pos.y > 1080 || pos.x < 0 || pos.x > 1920)
            bullets.erase(bullets.begin() + i);
        else
            ++i;
    }
}

sf::Vector2f snapDirection(sf::Vector2f dir)
{
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len != 0.f)
    {
        dir.x /= len;
        dir.y /= len;
    }

    std::vector<sf::Vector2f> fixedDirs = {
        {0.f, -1.f},
        {-0.707f, -0.707f},
        {0.707f, -0.707f},
        {-1.f, 0.f},
        {1.f, 0.f}};

    sf::Vector2f bestDir = fixedDirs[0];
    float maxDot = dir.x * bestDir.x + dir.y * bestDir.y;
    for (auto &d : fixedDirs)
    {
        float dot = dir.x * d.x + dir.y * d.y;
        if (dot > maxDot)
        {
            maxDot = dot;
            bestDir = d;
        }
    }
    return bestDir;
}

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
    int maxGap = 180;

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
              float moveSpeed, float jumpSpeed,
              unsigned windowWidth)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    {
        sPers.setScale(-1.f, 1.f);
        herroX += moveSpeed * deltaTime;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    {
        sPers.setScale(1.f, 1.f);
        herroX -= moveSpeed * deltaTime;
    }

    if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
         sf::Keyboard::isKeyPressed(sf::Keyboard::W)) &&
        onPlatform)
    {
        dy = -jumpSpeed;
    }

    if (herroX < 0)
        herroX = windowWidth;
    else if (herroX > windowWidth)
        herroX = 0;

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
    const unsigned WINDOW_WIDTH = window.getSize().x;
    const unsigned WINDOW_HEIGHT = window.getSize().y;

    constexpr float MOVE_SPEED = 500.f;
    constexpr float JUMP_SPEED = 1200.f;
    constexpr int PLATFORM_COUNT = 5;
    constexpr float GRAVITY = 1000.f;

    float cameraFollowHeight = WINDOW_HEIGHT / 4;
    float bottomOffset = 0.f;

    float herroX = WINDOW_WIDTH / 2.f;
    float herroY = 0.f;
    float dy = 0.f;
    float heroWidth = 0.f;
    float heroHeight = 0.f;
    float maxHeightReached = 0.f;

    point plat[PLATFORM_COUNT];
    float platWidth = 0.f;
    float platHeight = 0.f;
    float bottomHeight = 0.f;
    float bottomPlatHeight = 0.f;

    float score = 0.f;
    sf::Font font;
    if (!font.loadFromFile("C:/CppCourse/game/game/fonts/RobotoMono-VariableFont_wght.ttf"))
    {
        std::cerr << "cant load font!" << std::endl;
        return -1;
    }
    sf::Text scoreText = createScoreText(font, WINDOW_WIDTH);
    sf::Text gameOverText = createGameOverText(font, WINDOW_WIDTH, WINDOW_HEIGHT);

    sf::Texture background, ground, platform, hero;
    background.loadFromFile("C:/CppCourse/game/game/images/background.png");
    ground.loadFromFile("C:/CppCourse/game/game/images/ground.png");
    platform.loadFromFile("C:/CppCourse/game/game/images/platform.png");
    hero.loadFromFile("C:/CppCourse/game/game/images/hero.png");

    sf::Sprite sBackground(background);
    sf::Sprite sPlat(platform);
    sf::Sprite sPers(hero);

    sBackground.setScale(
        float(WINDOW_WIDTH) / background.getSize().x,
        float(WINDOW_HEIGHT) / background.getSize().y);

    platWidth = sPlat.getGlobalBounds().width;
    platHeight = sPlat.getGlobalBounds().height;

    createPlatforms(plat, PLATFORM_COUNT, WINDOW_WIDTH, WINDOW_HEIGHT, platWidth, platHeight);

    sf::Sprite sBottomPlat = createBottomPlatform(ground, WINDOW_WIDTH, WINDOW_HEIGHT, bottomHeight);
    bottomPlatHeight = sBottomPlat.getGlobalBounds().height;

    heroWidth = sPers.getGlobalBounds().width;
    heroHeight = sPers.getGlobalBounds().height;
    sPers.setOrigin(heroWidth / 2.f, heroHeight / 2.f);
    herroY = sBottomPlat.getPosition().y - heroHeight / 2.f;

    sf::Clock clock;

    std::vector<Bullet> bullets;
    float shootCooldown = 0.2f;
    float shootTimer = 0.f;
    sf::Vector2f bulletDir = {0.f, -1.f};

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

        moveHero(herroX, dy, onPlatform, deltaTime, sPers, MOVE_SPEED, JUMP_SPEED, WINDOW_WIDTH);

        if (!onPlatform)
        {
            dy += GRAVITY * deltaTime;
        }

        herroY += dy * deltaTime;

        if (dy < 0 && herroY < cameraFollowHeight)
        {
            float cameraShift = -dy * deltaTime;
            addScore(score, cameraShift * 0.05f);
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

        if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && shootTimer >= shootCooldown)
        {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            sf::Vector2f worldMousePos = window.mapPixelToCoords(mousePos);

            sf::Vector2f dir = {
                worldMousePos.x - herroX,
                worldMousePos.y - herroY};

            float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
            if (len != 0.f)
            {
                dir.x /= len;
                dir.y /= len;
            }

            dir = snapDirection(dir);

            bullets.push_back(createBullet(herroX, herroY, dir));
            shootTimer = 0.f;
        }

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

        updateScoreText(scoreText, score);
        window.clear();
        window.draw(sBackground);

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
        window.draw(scoreText);

        window.display();
    }

    return 0;
}
