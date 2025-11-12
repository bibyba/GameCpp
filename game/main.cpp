/*
TODO
1) Сделай нормальную стартовую платформу
2) Продумать логику появления платформ
3) Добавить ограничения в прыжке по бокам
4) Посмотреть как тут все работает по delta time , переделать
5) Изменить спрайт персонажа
6) изменить тестуру
*/

#include <SFML/Graphics.hpp>
#include <iostream>
#include <time.h>

using namespace sf;

struct point
{
    int x, y;
};

int main()
{
    constexpr unsigned WINDOW_WIDTH = 600;  // ширина экрана
    constexpr unsigned WINDOW_HEIGHT = 800; // высота экрана
    bool startPoint = true;
    srand(time(0));

    Font font;
    if (!font.loadFromFile("C:/CppCourse/game/game/fonts/RobotoMono-VariableFont_wght.ttf"))
    {
        std::cerr << "cant load font!!!" << std::endl;
        return -1;
    }

    Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setString("GAME OVER");
    gameOverText.setCharacterSize(60);
    gameOverText.setFillColor(Color::Red);
    gameOverText.setStyle(Text::Bold);
    gameOverText.setPosition(WINDOW_WIDTH / 2 - 150, WINDOW_HEIGHT / 2 - 30);

    RenderWindow window(VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Doodle Game!");
    window.setFramerateLimit(60);

    Texture t1, t2, t3;
    t1.loadFromFile("C:/CppCourse/game/game/images/background.png");
    t2.loadFromFile("C:/CppCourse/game/game/images/platform.png");
    t3.loadFromFile("C:/CppCourse/game/game/images/doodle.png");

    Sprite sBackground(t1), sPlat(t2), sPers(t3);

    sBackground.setScale(
        float(WINDOW_WIDTH) / t1.getSize().x,
        float(WINDOW_HEIGHT) / t1.getSize().y);

    // Платформы
    point plat[20];
    for (int i = 0; i < 10; i++)
    {
        plat[i].x = rand() % WINDOW_WIDTH;
        plat[i].y = rand() % WINDOW_HEIGHT;
    }

    // Персонаж
    int x = WINDOW_WIDTH / 2, y = WINDOW_HEIGHT / 2, h = 200;
    float dx = 0, dy = 0;

    // Отдельная нижняя платформа
    Sprite sBottomPlat(t2);
    float scaleX = float(WINDOW_WIDTH) / t2.getSize().x; // растягиваем по ширине
    float scaleY = 1.0f;                                 // оставляем высоту исходной платформы
    sBottomPlat.setScale(scaleX, scaleY);
    sBottomPlat.setPosition(0, WINDOW_HEIGHT - t2.getSize().y); // ставим внизу

    while (window.isOpen())
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();
        }

        // Горизонтальное движение
        if (Keyboard::isKeyPressed(Keyboard::Right))
            x += 3;
        if (Keyboard::isKeyPressed(Keyboard::Left))
            x -= 3;

        // Проверка столкновения с платформами
        bool onPlatform = false;

        // Проверка обычных платформ
        for (int i = 0; i < 10; i++)
        {
            if ((x + 50 > plat[i].x) && (x + 20 < plat[i].x + 68) &&
                (y + 70 > plat[i].y) && (y + 70 < plat[i].y + 14) && (dy > 0))
            {
                dy = 0;
                y = plat[i].y - 70; // фиксируем персонажа на платформе
                onPlatform = true;
            }
        }

        // Проверка нижней платформы
        if ((x + 50 > 0) && (x < WINDOW_WIDTH) &&
            (y + 70 > WINDOW_HEIGHT - t2.getSize().y) &&
            (y + 70 < WINDOW_HEIGHT) && (dy > 0) && startPoint)
        {
            dy = 0;
            y = WINDOW_HEIGHT - t2.getSize().y - 70; // фиксируем персонажа на нижней платформе
            onPlatform = true;
        }

        if (Keyboard::isKeyPressed(Keyboard::Space) && onPlatform)
        {
            dy = -10;
        }

        // Гравитация
        dy += 0.2;
        y += dy;

        // Прокрутка платформ
        if (y < h)
        {
            startPoint = false;
            for (int i = 0; i < 10; i++)
            {
                y = h;
                plat[i].y = plat[i].y - dy;
                if (plat[i].y > WINDOW_HEIGHT)
                {
                    plat[i].y = 0;
                    plat[i].x = rand() % WINDOW_WIDTH;
                }
            }
        }

        if (y > WINDOW_HEIGHT) // персонаж упал
        {
            window.draw(gameOverText); // рисуем надпись
            window.display();
            // Можно остановить игру или ждать закрытия окна
            sf::sleep(sf::seconds(2));
            break; // выход из игрового цикла
        }

        sPers.setPosition(x, y);
        window.clear();
        window.draw(sBackground);

        if (startPoint)
        {
            window.draw(sBottomPlat);
        }

        // Отрисовка обычных платформ
        for (int i = 0; i < 10; i++)
        {
            sPlat.setPosition(plat[i].x, plat[i].y);
            window.draw(sPlat);
        }

        window.draw(sPers);
        window.display();
    }

    return 0;
}
