#pragma once
#include <SFML/Graphics.hpp>

enum class ItemType
{
    Small,
    Fly,
    Score
};

class Item
{
public:
    ItemType type;
    sf::Sprite sprite;
    float x = 0, y = 0;
    float w = 0, h = 0;
    bool collected = false;

    Item() = default;
    Item(ItemType t, const sf::Sprite &spr, float px, float py);

    void draw(sf::RenderWindow &window);
    bool checkCollision(float heroX, float heroY, float heroW, float heroH);
};
