#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

class GameResources
{
public:
    sf::Font font;
    sf::Texture menuBackground;
    sf::Texture background;
    sf::Texture ground;
    sf::Texture platform;
    sf::Texture hero;
    sf::Texture movingPlatform;
    sf::Texture icePlatform;
    sf::Texture fakePlatform;

    GameResources() {}

    bool loadAll();

private:
    std::string pathMenuBackground = "C:/CppCourse/game/game/assets/images/menubackground.png";
    std::string pathFont = "C:/CppCourse/game/game/assets/fonts/RobotoMono-VariableFont_wght.ttf";
    std::string pathBackground = "C:/CppCourse/game/game/assets/images/background.png";
    std::string pathGround = "C:/CppCourse/game/game/assets/images/ground.png";
    std::string pathPlatform = "C:/CppCourse/game/game/assets/images/platform.png";
    std::string pathHero = "C:/CppCourse/game/game/assets/images/hero.png";
    std::string pathMovingPlatform = "C:/CppCourse/game/game/assets/images/moving_platform.png";
    std::string pathIcePlatform = "C:/CppCourse/game/game/assets/images/ice_platform.png";
    std::string pathFakePlatform = "C:/CppCourse/game/game/assets/images/fake_platform.png";
};
