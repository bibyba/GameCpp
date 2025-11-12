/*
TODO
1) Сделай нормальную стартовую платформу ( пока хотя бы в виде фигуры)
2) Продумать логику появления платформ
3) Добавить ограничения в прыжке по бокам
4) Посмотреть как тут все работает по delta time , переделать
5) Изменить спрайт персонажа
6) изменить тестуру
*/

#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>

struct point
{
    int x, y;
};

sf::Text createGameOverText(const sf::Font &font, unsigned windowWidth, unsigned windowHeight)
{
    sf::Text text;
    text.setFont(font);
    text.setString("GAME OVER");
    text.setCharacterSize(60);
    text.setFillColor(sf::Color::Red);
    text.setStyle(sf::Text::Bold);

    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(textBounds.left + textBounds.width / 2.f,
                   textBounds.top + textBounds.height / 2.f);
    text.setPosition(windowWidth / 2.f, windowHeight / 2.f);

    return text;
}

void createPlatforms(point plat[], int count, unsigned windowWidth, unsigned windowHeight)
{
    for (int i = 0; i < count; i++)
    {
        plat[i].x = std::rand() % windowWidth;
        plat[i].y = std::rand() % windowHeight;
    }
}

sf::Sprite createBottomPlatform(const sf::Texture &ground, unsigned windowWidth, unsigned windowHeight, float &bottomHeight)
{
    sf::Sprite sBottomPlat(ground);

    float scaleX = static_cast<float>(windowWidth) / ground.getSize().x;
    float scaleY = 1.0f;
    sBottomPlat.setScale(scaleX, scaleY);

    sBottomPlat.setPosition(0, windowHeight - ground.getSize().y);

    bottomHeight = sBottomPlat.getGlobalBounds().height;

    return sBottomPlat;
}

int main()
{
    constexpr unsigned WINDOW_WIDTH = 600;  // ширина экрана
    constexpr unsigned WINDOW_HEIGHT = 800; // высота экрана
    std::srand(static_cast<unsigned>(std::time(0)));

    sf::Font font;
    if (!font.loadFromFile("C:/CppCourse/game/game/fonts/RobotoMono-VariableFont_wght.ttf"))
    {
        std::cerr << "cant load font!" << std::endl;
        return -1;
    }

    sf::Text gameOverText = createGameOverText(font, WINDOW_WIDTH, WINDOW_HEIGHT);

    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Jumper Game!");
    window.setFramerateLimit(60);

    sf::Texture background, ground, platform, hero;
    background.loadFromFile("C:/CppCourse/game/game/images/background.png");
    ground.loadFromFile("C:/CppCourse/game/game/images/ground.png");
    platform.loadFromFile("C:/CppCourse/game/game/images/platform.png");
    hero.loadFromFile("C:/CppCourse/game/game/images/doodle.png");

    sf::Sprite sBackground(background), sPlat(platform), sPers(hero);

    sBackground.setScale(
        static_cast<float>(WINDOW_WIDTH) / background.getSize().x,
        static_cast<float>(WINDOW_HEIGHT) / background.getSize().y);

    point plat[20];
    createPlatforms(plat, 10, WINDOW_WIDTH, WINDOW_HEIGHT);

    float bottomHeight = 0;
    float bottomOffset = 0;
    sf::Sprite sBottomPlat = createBottomPlatform(ground, WINDOW_WIDTH, WINDOW_HEIGHT, bottomHeight);

    int herroX = WINDOW_WIDTH / 2;
    int cameraFollowHeight = 200;
    float persHeight = sPers.getGlobalBounds().height;
    int herroY = sBottomPlat.getPosition().y - persHeight;
    float dx = 0, dy = 0;

    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                window.close();
        }

        // Движение персонажа
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
            herroX += 3;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
            herroX -= 3;

        bool onPlatform = false;

        // Проверка столкновения с обычными платформами
        for (int i = 0; i < 10; i++)
        {
            if ((herroX + 50 > plat[i].x) && (herroX + 20 < plat[i].x + 68) &&
                (herroY + 70 > plat[i].y) && (herroY + 70 < plat[i].y + 14) && (dy > 0))
            {
                dy = 0;
                herroY = plat[i].y - 70;
                onPlatform = true;
            }
        }

        // Проверка столкновения со стартовой платформой
        float bottomPlatTop = WINDOW_HEIGHT - bottomHeight + bottomOffset;
        float persHeight = sPers.getGlobalBounds().height;

        std::cout << "herroY: " << herroY
                  << " | bottomPlatTop: "
                  << bottomPlatTop
                  << " | bottomOffset: "
                  << bottomOffset
                  << " | herroHeight: "
                  << persHeight
                  << std::endl;

        if (herroY + persHeight > bottomPlatTop)
        {
            dy = 0;
            herroY = bottomPlatTop - persHeight;
            onPlatform = true;
        }

        // Прыжок
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && onPlatform)
        {
            dy = -10;
        }

        // Гравитация
        dy += 0.2f;
        herroY += dy;

        // Подъём камеры, если персонаж выше пороговой высоты
        if (herroY < cameraFollowHeight)
        {
            float diff = cameraFollowHeight - herroY;
            herroY = cameraFollowHeight; // фиксируем персонажа
            bottomOffset += -dy;         // сдвиг нижней платформы

            if (bottomOffset > bottomHeight)
                bottomOffset = bottomHeight; // не поднимаем выше платформы

            // Сдвигаем обычные платформы
            for (int i = 0; i < 10; i++)
            {
                plat[i].y -= dy;
                if (plat[i].y > WINDOW_HEIGHT)
                {
                    plat[i].y = 0;
                    plat[i].x = std::rand() % WINDOW_WIDTH;
                }
            }
        }

        // Проверка падения персонажа
        if (herroY + persHeight >= WINDOW_HEIGHT)
        {

            std::cout << "herroYlast: "
                      << herroY
                      << " | herroHeightlast: "
                      << persHeight
                      << " | bottomPlatTop: "
                      << bottomPlatTop
                      << " | WINDOW_HEIGHT: "
                      << WINDOW_HEIGHT
                      << " | bottomOffset: "
                      << bottomOffset
                      << std::endl;

            window.clear();
            window.draw(gameOverText);
            window.display();
            sf::sleep(sf::seconds(2));
            break;
        }

        // Установка позиции персонажа
        sPers.setPosition(static_cast<float>(herroX), static_cast<float>(herroY));

        // Рендеринг
        window.clear();
        window.draw(sBackground);

        // Рисуем нижнюю платформу с учетом смещения
        sf::Sprite tempPlat = sBottomPlat;
        tempPlat.setTextureRect(sf::IntRect(
            0,
            0,
            ground.getSize().x,
            ground.getSize().y - static_cast<int>(bottomOffset)));
        tempPlat.setPosition(0, WINDOW_HEIGHT - ground.getSize().y + bottomOffset);
        window.draw(tempPlat);

        // Рисуем обычные платформы
        for (int i = 0; i < 10; i++)
        {
            sPlat.setPosition(static_cast<float>(plat[i].x), static_cast<float>(plat[i].y));
            window.draw(sPlat);
        }

        window.draw(sPers);
        window.display();
    }

    return 0;
}
