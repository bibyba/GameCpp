#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>
#include "Rate.h"

sf::Text createText(const sf::Font &font,
                    const std::string &str,
                    unsigned int size,
                    sf::Color color,
                    sf::Vector2f position,
                    sf::Uint32 style = sf::Text::Regular,
                    sf::Color outlineColor = sf::Color::Black,
                    float outlineThickness = 2.f);

sf::Text createTitle(const sf::Font &font, const sf::RenderWindow &window);

std::vector<sf::Text> createMenuItems(const std::vector<std::string> &items, const sf::Font &font, sf::RenderWindow &window);

std::string enterPlayerName(sf::RenderWindow &window, const sf::Font &font, Rate &rate, int playerScore);

void showRating(sf::RenderWindow &window, const sf::Font &font, Rate &rate);

bool loadBackground(const sf::Texture &texture, sf::Sprite &sprite, const sf::RenderWindow &window);

void updateMenuSelection(int &selected, int itemsCount, sf::Keyboard::Key key, sf::Sound &menuSelectSound);

int runMenu(sf::RenderWindow &window, const sf::Texture &texture, const sf::Font &font, sf::Sound &menuSelectSound);
