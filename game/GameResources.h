#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

class GameResources
{
public:
    sf::Font font;
    sf::Texture background;
    sf::Texture ground;
    sf::Texture platform;
    sf::Texture hero;
    sf::Texture movingPlatform;

    GameResources() {}

    bool loadAll();

private:
    std::string pathFont = "C:/CppCourse/game/game/fonts/RobotoMono-VariableFont_wght.ttf";
    std::string pathBackground = "C:/CppCourse/game/game/images/background.png";
    std::string pathGround = "C:/CppCourse/game/game/images/ground.png";
    std::string pathPlatform = "C:/CppCourse/game/game/images/platform.png";
    std::string pathHero = "C:/CppCourse/game/game/images/hero.png";
    std::string pathMovingPlatform = "C:/CppCourse/game/game/images/moving_platform.png";
};
