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
    std::string pathMenuBackground = "../../game/assets/images/menubackground.png";
    std::string pathFont = "../../game/assets/fonts/RobotoMono-VariableFont_wght.ttf";
    std::string pathBackground = "../../game/assets/images/background.png";
    std::string pathMountain = "../../game/assets/images/mountain.png";

    std::string pathGround = "../../game/assets/images/ground.png";
    std::string pathPlatform = "../../game/assets/images/platform.png";
    std::string pathHero = "../../game/assets/images/h.png";
    std::string pathMovingPlatform = "../../game/assets/images/moving_platform.png";
    std::string pathIcePlatform = "../../game/assets/images/ice_platform.png";
    std::string pathFakePlatform = "../../game/assets/images/fake_platform.png";
    std::string pathAssistPlatform = "../../game/assets/images/assist_platform.png";

    std::string pathheroDeath = "../../game/assets/images/herodie.png";
    std::string pathPlatformMonster = "../../game/assets/images/platform_monster.png";
    std::string pathFlyMonster = "../../game/assets/images/fly_monster.png";
    std::string pathEnemyDeath = "../../game/assets/images/enemydie.png";
    std::string pathCursor = "../../game/assets/images/cursor.png";
    std::string pathsMakeSmall = "../../game/assets/images/makesmall.png";
    std::string pathMakeFly = "../../game/assets/images/makefly.png";
    std::string pathCoin = "../../game/assets/images/coin.png";

    std::string pathMenuMusic = "../../game/assets/music/menu_track.ogg";
    std::string pathMenuSelect = "../../game/assets/music/menu_select.wav";
    std::string pathGameJump = "../../game/assets/music/jump.wav";
    std::string pathGameShot = "../../game/assets/music/shot.wav";
    std::string pathEnemyDie = "../../game/assets/music/enemy_die.wav";
    std::string pathHeroDie = "../../game/assets/music/hero_die.wav";

    std::string pathItem = "../../game/assets/music/item.wav";
    std::string pathTrack1 = "../../game/assets/music/track1.ogg";
};
