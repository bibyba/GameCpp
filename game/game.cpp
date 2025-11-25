#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>
#include <limits>
#include <cmath>
#include "game.h"
#include "GameResources.h"
#include "Constants.h"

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

sf::Text createScoreText(const sf::Font &font, int windowWidth)
{
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(SCORE_TEXT_SIZE);
    scoreText.setFillColor(SCORE_TEXT_COLOR);
    scoreText.setStyle(sf::Text::Bold);
    scoreText.setPosition(windowWidth - SCORE_TEXT_OFFSET_X, SCORE_TEXT_OFFSET_Y);
    return scoreText;
}

void addScore(float &score, float amount) { score += amount; }

void updateScoreText(sf::Text &scoreText, float score)
{
    scoreText.setString("Score: " + std::to_string(int(score)));
}

bullet createBullet(float heroX, float heroY, sf::Vector2f direction)
{
    bullet b;
    b.shape = sf::CircleShape(BULLET_RADIUS);
    b.shape.setFillColor(sf::Color::Black);
    b.shape.setOrigin(BULLET_RADIUS, BULLET_RADIUS);
    b.shape.setPosition(heroX, heroY);
    b.speed = BULLET_SPEED;
    b.dir = direction;
    return b;
}

void updateBullets(std::vector<bullet> &bullets, float deltaTime, int windowWidth, int windowHeight)
{
    for (size_t i = 0; i < bullets.size();)
    {
        bullets[i].shape.move(bullets[i].dir.x * bullets[i].speed * deltaTime,
                              bullets[i].dir.y * bullets[i].speed * deltaTime);

        sf::Vector2f pos = bullets[i].shape.getPosition();
        if (pos.y < 0 || pos.y > windowHeight || pos.x < 0 || pos.x > windowWidth)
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

    sf::Vector2f bestDir = FIXED_DIRECTIONS[0];
    float maxDot = dir.x * bestDir.x + dir.y * bestDir.y;
    for (auto &d : FIXED_DIRECTIONS)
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

void drawBullets(sf::RenderWindow &window, const std::vector<bullet> &bullets)
{
    for (const auto &b : bullets)
        window.draw(b.shape);
}

void createPlatforms(point plat[], int windowWidth, int windowHeight,
                     float platWidth, float platHeight)
{
    int firstPlatformY = windowHeight - PLATFORM_START_OFFSET_Y;

    for (int i = 0; i < PLATFORM_COUNT; i++)
    {
        plat[i].x = std::rand() % static_cast<int>(windowWidth - platWidth);
        plat[i].y = firstPlatformY;

        int gap = PLATFORM_MIN_GAP + std::rand() % (PLATFORM_MAX_GAP - PLATFORM_MIN_GAP + 1);
        firstPlatformY -= gap;

        if (firstPlatformY < 0)
            firstPlatformY = 0;
    }
}

void updatePlatforms(point plat[], float platWidth, float platHeight,
                     int windowWidth, int windowHeight,
                     float cameraShift)
{
    for (int i = 0; i < PLATFORM_COUNT; i++)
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
                                int windowWidth, int windowHeight,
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

bool isOnPlatform(float herroX, float herroY, float heroWidth, float heroHeight,
                  float platX, float platY, float platWidth, float platHeight,
                  float dy, float deltaTime)
{
    float trim = heroWidth * HERO_COLLISION_TRIM;

    float heroLeft = herroX - heroWidth * HERO_ORIGIN_SCALE + trim;
    float heroRight = herroX + heroWidth * HERO_ORIGIN_SCALE - trim;
    float heroBottom = herroY + heroHeight * HERO_ORIGIN_SCALE;

    float nextHeroBottom = heroBottom + dy * deltaTime;

    float platLeft = platX;
    float platRight = platX + platWidth;
    float platTop = platY;

    return (dy > 0 &&
            heroBottom <= platTop + EPSILON &&
            nextHeroBottom >= platTop - EPSILON &&
            heroRight > platLeft &&
            heroLeft < platRight);
}

void moveHero(float &herroX, float &dy, bool onPlatform,
              float deltaTime, sf::Sprite &sPers,
              int windowWidth)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    {
        sPers.setScale(-1.f, 1.f);
        herroX += HERO_MOVE_SPEED * deltaTime;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    {
        sPers.setScale(1.f, 1.f);
        herroX -= HERO_MOVE_SPEED * deltaTime;
    }

    if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
         sf::Keyboard::isKeyPressed(sf::Keyboard::W)) &&
        onPlatform)
    {
        dy = -HERO_JUMP_SPEED;
    }

    if (herroX < 0)
        herroX = windowWidth;
    else if (herroX > windowWidth)
        herroX = 0;

    sPers.setPosition(herroX, sPers.getPosition().y);
}

sf::Text createGameOverText(const sf::Font &font,
                            int windowWidth, int windowHeight)
{
    sf::Text text;
    text.setFont(font);
    text.setString("GAME OVER");
    text.setCharacterSize(GAME_OVER_TEXT_SIZE);
    text.setFillColor(GAME_OVER_TEXT_COLOR);
    text.setStyle(sf::Text::Bold);

    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width * HERO_ORIGIN_SCALE,
                   bounds.top + bounds.height * HERO_ORIGIN_SCALE);
    text.setPosition(windowWidth * HERO_ORIGIN_SCALE, windowHeight * HERO_ORIGIN_SCALE);

    return text;
}

// ===================== Главная функция =====================
int runGame(sf::RenderWindow &window)
{
    const int WINDOW_WIDTH = window.getSize().x;
    const int WINDOW_HEIGHT = window.getSize().y;

    float cameraFollowHeight = WINDOW_HEIGHT * CAMERA_FOLLOW_RATIO;
    float bottomOffset = INITIAL_BOTTOM_OFFSET;

    float herroX = WINDOW_WIDTH * HERO_ORIGIN_SCALE;

    float herroY{}, dy{}, heroWidth{}, heroHeight{};

    float platWidth{}, platHeight{}, bottomHeight{}, bottomPlatHeight{};

    float shootTimer{}, score{};

    point plat[PLATFORM_COUNT];

    GameResources res;
    if (!res.loadAll())
        return -1;

    sf::Text scoreText = createScoreText(res.font, WINDOW_WIDTH);
    sf::Text gameOverText = createGameOverText(res.font, WINDOW_WIDTH, WINDOW_HEIGHT);

    sf::Sprite sBackground(res.background);
    sf::Sprite sPlat(res.platform);
    sf::Sprite sPers(res.hero);
    sf::Texture &groundTex = res.ground;

    sBackground.setScale(
        static_cast<float>(WINDOW_WIDTH) / res.background.getSize().x,
        static_cast<float>(WINDOW_HEIGHT) / res.background.getSize().y);

    platWidth = sPlat.getGlobalBounds().width;
    platHeight = sPlat.getGlobalBounds().height;

    createPlatforms(plat, WINDOW_WIDTH, WINDOW_HEIGHT, platWidth, platHeight);

    sf::Sprite sBottomPlat = createBottomPlatform(groundTex, WINDOW_WIDTH, WINDOW_HEIGHT, bottomHeight);
    bottomPlatHeight = sBottomPlat.getGlobalBounds().height;

    heroWidth = sPers.getGlobalBounds().width;
    heroHeight = sPers.getGlobalBounds().height;
    sPers.setOrigin(heroWidth * HERO_ORIGIN_SCALE, heroHeight * HERO_ORIGIN_SCALE);
    herroY = sBottomPlat.getPosition().y - heroHeight * HERO_ORIGIN_SCALE;

    sf::Clock clock;
    std::vector<bullet> bullets;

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
            if (isOnPlatform(herroX, herroY, heroWidth, heroHeight,
                             plat[i].x, plat[i].y,
                             platWidth, platHeight, dy, deltaTime))
            {
                dy = 0.f;
                herroY = plat[i].y - heroHeight * HERO_ORIGIN_SCALE;
                onPlatform = true;
            }
        }

        float bottomPlatTop = WINDOW_HEIGHT - bottomHeight + bottomOffset;

        if (isOnPlatform(herroX, herroY, heroWidth, heroHeight,
                         0.f, bottomPlatTop,
                         static_cast<float>(WINDOW_WIDTH), bottomPlatHeight, dy, deltaTime) &&
            bottomPlatTop < WINDOW_HEIGHT)
        {
            dy = 0.f;
            herroY = bottomPlatTop - heroHeight * HERO_ORIGIN_SCALE;
            onPlatform = true;
        }

        moveHero(herroX, dy, onPlatform, deltaTime, sPers, WINDOW_WIDTH);

        if (!onPlatform)
            dy += GRAVITY * deltaTime;

        herroY += dy * deltaTime;

        if (dy < 0 && herroY < cameraFollowHeight)
        {
            float cameraShift = -dy * deltaTime;
            addScore(score, cameraShift * 0.05f);
            herroY = cameraFollowHeight;
            bottomOffset += cameraShift;
            if (bottomOffset > bottomHeight)
                bottomOffset = bottomHeight;

            updatePlatforms(plat, platWidth, platHeight, WINDOW_WIDTH, WINDOW_HEIGHT, cameraShift);
        }

        shootTimer += deltaTime;

        if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && shootTimer >= BULLET_SHOOT_COOLDOWN)
        {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            sf::Vector2f worldMousePos = window.mapPixelToCoords(mousePos);

            sf::Vector2f dir = {worldMousePos.x - herroX,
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

        updateBullets(bullets, deltaTime, WINDOW_WIDTH, WINDOW_HEIGHT);

        if (herroY + heroHeight * HERO_ORIGIN_SCALE >= WINDOW_HEIGHT)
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
            groundTex.getSize().x,
            groundTex.getSize().y - static_cast<int>(bottomOffset)));
        sBottomPlat.setPosition(0, WINDOW_HEIGHT - groundTex.getSize().y + bottomOffset);
        window.draw(sBottomPlat);

        for (int i = 0; i < PLATFORM_COUNT; i++)
        {
            sPlat.setPosition(plat[i].x, plat[i].y);
            window.draw(sPlat);
        }

        drawBullets(window, bullets);
        window.draw(sPers);
        window.draw(scoreText);

        window.display();
    }

    return 0;
}
