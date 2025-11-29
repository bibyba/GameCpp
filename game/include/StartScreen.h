#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Hero.h"
#include "Platform.h"

void showStartScreen(sf::RenderWindow &window, Hero &hero,
                     sf::Sprite &background, sf::Sprite &sBottom,
                     float bottomBaseY, float bottomOffset,
                     std::vector<Platform> &plats, const sf::Font &font,
                     int W, int H);
