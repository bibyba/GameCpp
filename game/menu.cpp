#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "game.h"

sf::Text createTitle(const sf::Font &font, const sf::RenderWindow &window)
{
    sf::Text title;
    title.setFont(font);
    title.setString("Void Jump");
    title.setCharacterSize(110);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color(255, 165, 0));
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(3.f);

    sf::FloatRect bounds = title.getLocalBounds();
    title.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
    title.setPosition(window.getSize().x / 2.f, window.getSize().y / 4.f); // сверху, выше меню

    return title;
}

std::vector<sf::Text> createMenuItems(const std::vector<std::string> &items, const sf::Font &font, sf::RenderWindow &window)
{
    std::vector<sf::Text> menuText(items.size());

    for (size_t i = 0; i < items.size(); i++)
    {
        menuText[i].setFont(font);
        menuText[i].setString(items[i]);
        menuText[i].setCharacterSize(48);
        menuText[i].setStyle(sf::Text::Bold);
        menuText[i].setOutlineColor(sf::Color::Black);
        menuText[i].setOutlineThickness(2.f);

        sf::FloatRect bounds = menuText[i].getLocalBounds();
        menuText[i].setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
        menuText[i].setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f + i * 80.f);
    }

    return menuText;
}

bool loadBackground(const std::string &path,
                    sf::Texture &texture,
                    sf::Sprite &sprite,
                    const sf::RenderWindow &window)
{
    if (!texture.loadFromFile(path))
    {
        std::cerr << "Не удалось загрузить фон меню: " << path << std::endl;
        return false;
    }

    sprite.setTexture(texture);

    float scaleX = (float)window.getSize().x / texture.getSize().x;
    float scaleY = (float)window.getSize().y / texture.getSize().y;
    sprite.setScale(scaleX, scaleY);

    return true;
}

int runMenu(sf::RenderWindow &window, const sf::Font &font)
{
    sf::Text title = createTitle(font, window);
    std::vector<std::string> items = {"Play", "Settings", "Exit"};
    std::vector<sf::Text> menuText = createMenuItems(items, font, window);
    int selected = 0;

    sf::Texture backgroundTexture;
    sf::Sprite background;
    bool bgLoaded = loadBackground(
        "C:/CppCourse/game/game/images/menubackground.png",
        backgroundTexture,
        background,
        window);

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

        for (size_t i = 0; i < items.size(); i++)
        {
            menuText[i].setFillColor((int)i == selected ? sf::Color(255, 165, 0) : sf::Color::White);
        }

        window.clear(sf::Color::Black);
        if (bgLoaded)
            window.draw(background);

        window.draw(title);
        for (auto &t : menuText)
            window.draw(t);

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

        if (choice == 0)
        {
            int gameResult = runGame(window);

            if (gameResult == 1)
            {
                running = false;
            }
        }
        else if (choice == 1)
        {
        }
        else if (choice == 2)
        {
            running = false;
        }
    }

    window.close();
    return 0;
}
