#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>

class GameResources
{
public:
    sf::Font font;
    sf::Texture menuBackground;
    sf::Texture background;
    sf::Texture mountain;
    sf::Texture ground;
    sf::Texture platform;
    sf::Texture hero;
    sf::Texture movingPlatform;
    sf::Texture icePlatform;
    sf::Texture fakePlatform;
    sf::Texture assistPlatform;

    sf::Texture heroDeath;
    sf::Texture platformMonster;
    sf::Texture flyMonster;
    sf::Texture enemyDeath;
    sf::Texture cursor;
    sf::Texture smallItem;
    sf::Texture flyItem;
    sf::Texture coinItem;

    sf::Music menuMusic;
    sf::SoundBuffer menuSelectBuffer;
    sf::Sound menuSelectSound;

    sf::SoundBuffer gameJumpBuffer;
    sf::Sound gameJumpSound;

    sf::SoundBuffer gameShotBuffer;
    sf::Sound gameShotSound;

    sf::SoundBuffer gameEnemyDieBuffer;
    sf::Sound gameEnemyDieSound;

    sf::SoundBuffer gameHeroDieBuffer;
    sf::Sound gameHeroDieSound;

    sf::SoundBuffer gameItemBuffer;
    sf::Sound gameItemSound;

    sf::Music gameTrack1;

    GameResources() {}
    bool loadAll();

private:
    std::string pathMenuBackground = "C:/CppCourse/game/game/assets/images/menubackground.png";
    std::string pathFont = "C:/CppCourse/game/game/assets/fonts/RobotoMono-VariableFont_wght.ttf";
    std::string pathBackground = "C:/CppCourse/game/game/assets/images/background.png";
    std::string pathMountain = "C:/CppCourse/game/game/assets/images/mountain.png";

    std::string pathGround = "C:/CppCourse/game/game/assets/images/ground.png";
    std::string pathPlatform = "C:/CppCourse/game/game/assets/images/platform.png";
    std::string pathHero = "C:/CppCourse/game/game/assets/images/h.png";
    std::string pathMovingPlatform = "C:/CppCourse/game/game/assets/images/moving_platform.png";
    std::string pathIcePlatform = "C:/CppCourse/game/game/assets/images/ice_platform.png";
    std::string pathFakePlatform = "C:/CppCourse/game/game/assets/images/fake_platform.png";
    std::string pathAssistPlatform = "C:/CppCourse/game/game/assets/images/assist_platform.png";

    std::string pathheroDeath = "C:/CppCourse/game/game/assets/images/herodie.png";
    std::string pathPlatformMonster = "C:/CppCourse/game/game/assets/images/platform_monster.png";
    std::string pathFlyMonster = "C:/CppCourse/game/game/assets/images/fly_monster.png";
    std::string pathEnemyDeath = "C:/CppCourse/game/game/assets/images/enemydie.png";
    std::string pathCursor = "C:/CppCourse/game/game/assets/images/cursor.png";
    std::string pathsMakeSmall = "C:/CppCourse/game/game/assets/images/makesmall.png";
    std::string pathMakeFly = "C:/CppCourse/game/game/assets/images/makefly.png";
    std::string pathCoin = "C:/CppCourse/game/game/assets/images/coin.png";

    std::string pathMenuMusic = "C:/CppCourse/game/game/assets/music/menu_track.ogg";
    std::string pathMenuSelect = "C:/CppCourse/game/game/assets/music/menu_select.wav";
    std::string pathGameJump = "C:/CppCourse/game/game/assets/music/jump.wav";
    std::string pathGameShot = "C:/CppCourse/game/game/assets/music/shot.wav";
    std::string pathEnemyDie = "C:/CppCourse/game/game/assets/music/enemy_die.wav";
    std::string pathHeroDie = "C:/CppCourse/game/game/assets/music/hero_die.wav";

    std::string pathItem = "C:/CppCourse/game/game/assets/music/item.wav";
    std::string pathTrack1 = "C:/CppCourse/game/game/assets/music/track1.ogg";
};
