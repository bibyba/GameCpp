#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>
#include <limits>

struct point
{
    float x, y;
};

constexpr int PLATFORM_COUNT = 5;

void createPlatforms(point plat[], int count,
                     unsigned windowWidth, unsigned windowHeight,
                     float platWidth, float platHeight)
{
    int minGap = 100; // минимальный вертикальный промежуток
    int maxGap = 190; // максимальный вертикальный промежуток

    int currentY = windowHeight - 200; // стартовая позиция первой платформы снизу

    for (int i = 0; i < count; i++)
    {
        plat[i].x = std::rand() % static_cast<int>(windowWidth - platWidth);
        plat[i].y = currentY;

        int gap = minGap + std::rand() % (maxGap - minGap + 1);
        currentY -= gap;

        if (currentY < 0)
            currentY = 0;
    }
}

void updatePlatforms(point plat[], int count,
                     float platWidth, float platHeight,
                     unsigned windowWidth, unsigned windowHeight,
                     float cameraShift)
{
    for (int i = 0; i < count; i++)
    {
        plat[i].y += cameraShift; // двигаем на сдвиг камеры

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
    const float EPS = 5.f; // игровой эпсилон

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
              float moveSpeed = 600.f, float jumpSpeed = 800.f)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
    {
        sPers.setScale(-1.f, 1.f);
        herroX += moveSpeed * deltaTime;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
    {
        sPers.setScale(1.f, 1.f);
        herroX -= moveSpeed * deltaTime;
    }

    if ((sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
         sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) &&
        onPlatform)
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

int main()
{
    constexpr unsigned WINDOW_WIDTH = 600;
    constexpr unsigned WINDOW_HEIGHT = 800;

    std::srand(static_cast<unsigned>(std::time(0)));

    sf::Font font;
    if (!font.loadFromFile("C:/CppCourse/game/game/fonts/RobotoMono-VariableFont_wght.ttf"))
    {
        std::cerr << "cant load font!" << std::endl;
        return -1;
    }

    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
                            "Jumper Game!");

    sf::Texture background, ground, platform, hero;

    background.loadFromFile("C:/CppCourse/game/game/images/background.png");
    ground.loadFromFile("C:/CppCourse/game/game/images/ground.png");
    platform.loadFromFile("C:/CppCourse/game/game/images/platform.png");
    hero.loadFromFile("C:/CppCourse/game/game/images/hero.png");

    sf::Sprite sBackground(background),
        sPlat(platform),
        sPers(hero);

    sBackground.setScale(
        float(WINDOW_WIDTH) / background.getSize().x,
        float(WINDOW_HEIGHT) / background.getSize().y);

    float platWidth = sPlat.getGlobalBounds().width;
    float platHeight = sPlat.getGlobalBounds().height;

    point plat[PLATFORM_COUNT];
    createPlatforms(plat, PLATFORM_COUNT,
                    WINDOW_WIDTH, WINDOW_HEIGHT,
                    platWidth, platHeight);

    float bottomHeight = 0, bottomOffset = 0;
    sf::Sprite sBottomPlat = createBottomPlatform(
        ground, WINDOW_WIDTH, WINDOW_HEIGHT, bottomHeight);

    float cameraFollowHeight = 200.f;

    float dx = 0.f, dy = 0.f;
    float heroWidth = sPers.getGlobalBounds().width;
    float heroHeight = sPers.getGlobalBounds().height;

    sPers.setOrigin(heroWidth / 2.f, heroHeight / 2.f);

    float herroX = WINDOW_WIDTH / 2.f;
    float herroY = sBottomPlat.getPosition().y - heroHeight / 2.f;

    sf::Clock clock;
    sf::Text gameOverText = createGameOverText(font, WINDOW_WIDTH, WINDOW_HEIGHT);

    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();
        sf::Event e;

        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                window.close();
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
        float bottomPlatHeight = 1.f;

        if (isOnPlatform(herroX, herroY,
                         heroWidth, heroHeight,
                         0.f, bottomPlatTop,
                         float(WINDOW_WIDTH), bottomPlatHeight, dy, deltaTime))
        {
            dy = 0;
            herroY = bottomPlatTop - heroHeight / 2.f;
            onPlatform = true;
        }

        moveHero(herroX, dy, onPlatform, deltaTime, sPers);

        if (!onPlatform)
        {
            float gravity = 1000.f;
            dy += gravity * deltaTime;
        }

        herroY += dy * deltaTime;
        if (dy < 0 && herroY < cameraFollowHeight)
        {
            // на сколько нужно поднять камеру
            float cameraShift = -dy * deltaTime;

            // фиксируем героя на линии камеры
            herroY = cameraFollowHeight;

            // двигаем нижнюю платформу
            bottomOffset += cameraShift;
            if (bottomOffset > bottomHeight)
                bottomOffset = bottomHeight;

            // двигаем обычные платформы
            updatePlatforms(plat, PLATFORM_COUNT,
                            platWidth, platHeight,
                            WINDOW_WIDTH, WINDOW_HEIGHT,
                            cameraShift);
        }
        // Game Over
        if (herroY + heroHeight / 2.f >= WINDOW_HEIGHT)
        {
            window.clear();
            window.draw(gameOverText);
            window.display();
            sf::sleep(sf::seconds(2));
            break;
        }

        sPers.setPosition(herroX, herroY);

        window.clear();
        window.draw(sBackground);

        // Нижняя платформа
        sf::Sprite tempPlat = sBottomPlat;
        tempPlat.setTextureRect(sf::IntRect(
            0, 0,
            ground.getSize().x,
            ground.getSize().y - int(bottomOffset)));
        tempPlat.setPosition(0, WINDOW_HEIGHT - ground.getSize().y + bottomOffset);
        window.draw(tempPlat);

        // Обычные платформы
        for (int i = 0; i < PLATFORM_COUNT; i++)
        {
            sPlat.setPosition(float(plat[i].x), float(plat[i].y));
            window.draw(sPlat);
        }

        window.draw(sPers);
        window.display();
    }

    return 0;
}
