#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>
#include <limits>
#include "game.h"

sf::Text createTitle(const sf::Font &font, const sf::RenderWindow &window)
{
    sf::Text title;
    title.setFont(font);
    title.setString("Void Jump");
    title.setCharacterSize(110); // крупный шрифт для заголовка
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color(255, 165, 0));
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(3.f);

    sf::FloatRect bounds = title.getLocalBounds();
    title.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
    title.setPosition(window.getSize().x / 2.f, window.getSize().y / 4.f); // сверху, выше меню

    return title;
}

int runMenu(sf::RenderWindow &window, const sf::Font &font)
{

    sf::Text title = createTitle(font, window);
    std::vector<std::string> items = {
        "Play",
        "Settings",
        "Exit"};

    std::vector<sf::Text> menuText(items.size());
    int selected = 0;

    // Настройка пунктов меню
    for (size_t i = 0; i < items.size(); i++)
    {
        menuText[i].setFont(font);
        menuText[i].setString(items[i]);
        menuText[i].setCharacterSize(48);              // больше шрифт
        menuText[i].setStyle(sf::Text::Bold);          // жирный
        menuText[i].setOutlineColor(sf::Color::Black); // контур
        menuText[i].setOutlineThickness(2.f);

        sf::FloatRect bounds = menuText[i].getLocalBounds();
        menuText[i].setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
        menuText[i].setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f + i * 80.f);
    }

    // -------------------------------
    // Загружаем фон
    sf::Texture backgroundTexture;
    sf::Sprite background;

    if (backgroundTexture.loadFromFile("C:/CppCourse/game/game/images/menubackground.png"))
    {
        background.setTexture(backgroundTexture);

        // Масштабируем под размер окна
        float scaleX = static_cast<float>(window.getSize().x) / backgroundTexture.getSize().x;
        float scaleY = static_cast<float>(window.getSize().y) / backgroundTexture.getSize().y;
        background.setScale(scaleX, scaleY);
    }
    else
    {
        std::cerr << "Не удалось загрузить фон меню! Используется пустой фон." << std::endl;
    }
    // -------------------------------

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Up)
                {
                    selected--;
                    if (selected < 0)
                        selected = items.size() - 1;
                }
                if (event.key.code == sf::Keyboard::Down)
                {
                    selected++;
                    if (selected >= (int)items.size())
                        selected = 0;
                }
                if (event.key.code == sf::Keyboard::Enter)
                {
                    return selected;
                }
            }
        }

        // Цвета пунктов меню
        for (size_t i = 0; i < items.size(); i++)
        {
            menuText[i].setFillColor((int)i == selected ? sf::Color(255, 165, 0) : sf::Color::White);
        }

        // Рисуем
        window.clear(sf::Color::Black); // на случай, если фон не загрузился
        if (backgroundTexture.getSize().x > 0 && backgroundTexture.getSize().y > 0)
            window.draw(background); // рисуем фон

        window.draw(title);
        for (auto &t : menuText)
            window.draw(t); // рисуем текст меню

        window.display();
    }

    return -1;
}

int main()
{
    sf::VideoMode mode = sf::VideoMode::getDesktopMode();
    sf::RenderWindow window(mode, "Game", sf::Style::Fullscreen);

    sf::Font font;
    if (!font.loadFromFile("C:/CppCourse/game/game/fonts/RobotoMono-VariableFont_wght.ttf"))
    {
        std::cerr << "Не удалось загрузить шрифт!" << std::endl;
        return -1;
    }

    bool running = true;

    while (running && window.isOpen())
    {
        int choice = runMenu(window, font);

        if (choice == 0) // Play
        {
            int gameResult = runGame(window);

            if (gameResult == 1)
            {
                running = false; // выходим полностью
            }
            // иначе вернёмся в меню автоматически
        }
        else if (choice == 1)
        {
            // настройки
        }
        else if (choice == 2) // Exit
        {
            running = false;
        }
    }

    window.close();
    return 0;
}
