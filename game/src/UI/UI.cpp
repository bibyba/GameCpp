#include "UI.h"
#include "Constants.h"
#include <iostream>

sf::Text createText(const sf::Font &font,
                    const std::string &str,
                    unsigned int size,
                    sf::Color color,
                    sf::Vector2f position,
                    sf::Uint32 style,
                    sf::Color outlineColor,
                    float outlineThickness)
{
    sf::Text text;
    text.setFont(font);
    text.setString(str);
    text.setCharacterSize(size);
    text.setFillColor(color);
    text.setPosition(position);
    text.setStyle(style);
    text.setOutlineColor(outlineColor);
    text.setOutlineThickness(outlineThickness);
    return text;
}

sf::Text createTitle(const sf::Font &font, const sf::RenderWindow &window)
{
    sf::Text title = createText(
        font,
        "Void Jump",
        UI_TITLE_SIZE,
        UI_TITLE_COLOR,
        {0.f, 0.f},
        sf::Text::Bold);
    sf::FloatRect bounds = title.getLocalBounds();
    title.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
    title.setPosition(window.getSize().x / 2.f, window.getSize().y / UI_TITLE_POSITION_Y_RATIO);
    return title;
}

std::vector<sf::Text> createMenuItems(const std::vector<std::string> &items, const sf::Font &font, sf::RenderWindow &window)
{
    std::vector<sf::Text> menuText;
    float startY = window.getSize().y / UI_MENU_START_Y_RATIO;
    float spacing = UI_MENU_SPACING;

    for (size_t i = 0; i < items.size(); ++i)
    {
        sf::Text text = createText(
            font,
            items[i],
            UI_MENU_ITEM_SIZE,
            UI_MENU_ITEM_COLOR,
            {0.f, 0.f},
            sf::Text::Bold);
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
        text.setPosition(window.getSize().x / 2.f, startY + i * spacing);
        menuText.push_back(text);
    }

    return menuText;
}

std::string enterPlayerName(sf::RenderWindow &window, const sf::Font &font, Rate &rate, int playerScore)
{
    sf::Text titleBase = createText(
        font,
        "New Record! Your place: ",
        UI_NAME_ENTRY_TITLE_SIZE,
        UI_NAME_ENTRY_TITLE_COLOR,
        {UI_NAME_ENTRY_TITLE_X, UI_NAME_ENTRY_TITLE_Y});
    int place = rate.getFuturePlace(playerScore);
    sf::Text titlePlace = createText(
        font,
        (place != -1 ? std::to_string(place) : "not in rate"),
        UI_NAME_ENTRY_TITLE_SIZE,
        UI_NAME_ENTRY_PLACE_COLOR,
        {UI_NAME_ENTRY_TITLE_X + titleBase.getLocalBounds().width, UI_NAME_ENTRY_TITLE_Y});
    sf::Text hint1 = createText(
        font,
        "Enter your name: (Esc to skip)",
        UI_NAME_ENTRY_HINT_SIZE,
        UI_NAME_ENTRY_HINT_COLOR,
        {UI_NAME_ENTRY_TITLE_X, UI_NAME_ENTRY_HINT_Y});
    sf::Text input = createText(
        font,
        "",
        UI_NAME_ENTRY_INPUT_SIZE,
        UI_NAME_ENTRY_INPUT_COLOR,
        {UI_NAME_ENTRY_TITLE_X, UI_NAME_ENTRY_INPUT_Y});

    std::string name;
    sf::Clock cursorClock;
    bool cursorVisible = true;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
                return "";
            }

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                return "";

            if (event.type == sf::Event::TextEntered)
            {
                if (event.text.unicode == 8 && !name.empty())
                    name.pop_back();
                else if (event.text.unicode == 13 && !name.empty())
                    return name;
                else if (event.text.unicode < 128 && name.size() < UI_NAME_ENTRY_MAX_LENGTH)
                {
                    char c = static_cast<char>(event.text.unicode);
                    if (std::isalnum(c))
                        name += c;
                }
            }
        }

        if (cursorClock.getElapsedTime().asSeconds() >= UI_NAME_ENTRY_CURSOR_BLINK_TIME)
        {
            cursorVisible = !cursorVisible;
            cursorClock.restart();
        }

        std::string displayName = name;
        if (cursorVisible)
            displayName += "_";
        input.setString(displayName);

        window.clear(sf::Color::Black);
        window.draw(titleBase);
        window.draw(titlePlace);
        window.draw(hint1);
        window.draw(input);
        window.display();
    }

    return "";
}

void showRating(sf::RenderWindow &window, const sf::Font &font, Rate &rate)
{
    std::vector<Player> topPlayers = rate.getTopPlayers();
    std::vector<sf::Text> texts;

    sf::Text title = createText(
        font,
        "Top Players",
        UI_RATING_TITLE_SIZE,
        UI_RATING_TITLE_COLOR,
        {window.getSize().x / 2.f, UI_RATING_TITLE_Y},
        sf::Text::Bold);
    sf::FloatRect tb = title.getLocalBounds();
    title.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);

    float startY = UI_RATING_START_Y;
    float lineHeight = UI_RATING_LINE_HEIGHT;
    float colIndexX = window.getSize().x * UI_RATING_COL_INDEX_RATIO;
    float colNameX = window.getSize().x * UI_RATING_COL_NAME_RATIO;
    float colScoreX = window.getSize().x * UI_RATING_COL_SCORE_RATIO;

    for (size_t i = 0; i < topPlayers.size(); ++i)
    {
        texts.push_back(createText(
            font,
            std::to_string(i + 1) + ".",
            UI_RATING_ITEM_SIZE,
            UI_RATING_ITEM_COLOR,
            {colIndexX, startY + i * lineHeight}));
        texts.push_back(createText(
            font,
            topPlayers[i].name,
            UI_RATING_ITEM_SIZE,
            UI_RATING_ITEM_COLOR,
            {colNameX, startY + i * lineHeight}));
        texts.push_back(createText(
            font,
            std::to_string(topPlayers[i].score),
            UI_RATING_ITEM_SIZE,
            UI_RATING_SCORE_COLOR,
            {colScoreX, startY + i * lineHeight}));
    }

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
                return;
        }

        window.clear(sf::Color::Black);
        window.draw(title);
        for (auto &t : texts)
            window.draw(t);
        window.display();
    }
}

bool loadBackground(const sf::Texture &texture, sf::Sprite &sprite, const sf::RenderWindow &window)
{
    sprite.setTexture(texture);
    float scaleX = (float)window.getSize().x / texture.getSize().x;
    float scaleY = (float)window.getSize().y / texture.getSize().y;
    sprite.setScale(scaleX, scaleY);
    return true;
}

void updateMenuSelection(int &selected, int itemsCount, sf::Keyboard::Key key, sf::Sound &menuSelectSound)
{
    bool changed = false;

    if (key == sf::Keyboard::Up)
    {
        selected--;
        if (selected < 0)
            selected = itemsCount - 1;
        changed = true;
    }
    else if (key == sf::Keyboard::Down)
    {
        selected++;
        if (selected >= itemsCount)
            selected = 0;
        changed = true;
    }

    if (changed)
    {
        menuSelectSound.play();
    }
}

int runMenu(sf::RenderWindow &window, const sf::Texture &texture, const sf::Font &font, sf::Sound &menuSelectSound)
{
    sf::Text title = createTitle(font, window);
    std::vector<std::string> items = {"Play", "Rating", "Exit"};
    std::vector<sf::Text> menuText = createMenuItems(items, font, window);
    int selected = 0;

    sf::Sprite background;
    bool bgLoaded = loadBackground(texture, background, window);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed)
            {
                updateMenuSelection(selected, items.size(), event.key.code, menuSelectSound);
                if (event.key.code == sf::Keyboard::Enter)
                    return selected;
            }
        }

        for (size_t i = 0; i < items.size(); i++)
            menuText[i].setFillColor((int)i == selected ? UI_TITLE_COLOR : UI_MENU_ITEM_COLOR);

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
