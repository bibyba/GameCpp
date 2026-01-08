#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

#include "GameResources.h"
#include "Hero.h"
#include "PlatformSystem.h"
#include "BulletSystem.h"
#include "FloatingTextManager.h"
#include "Score.h"
#include "GameOver.h"
#include "Enemy.h"

enum class GameState
{
    WAITING_SCREEN,
    PLAYING,
    GAME_OVER
};

class Game
{
public:
    Game(sf::RenderWindow &window, GameResources &resources);
    int run();

private:
    sf::RenderWindow &window;
    GameResources &resources;
    GameState currentState{GameState::WAITING_SCREEN};

    bool musicPaused = false;
    sf::Time musicPausedTime;

    int W{};
    int H{};

    sf::Clock clock;
    float shootTimer{0.f};

    float bottomOffset{0.f};
    float bottomBaseY{};
    float bottomHeight{};
    float cameraFollowY{};
    bool spacePressed = false;

    sf::Sprite bg;
    sf::Sprite sBottom;
    sf::Sprite cursorSprite;

    Hero hero;
    PlatformSystem platformSystem;
    BulletSystem bulletSystem;
    FloatingTextManager floatingTextManager;
    Score score;
    GameOver gameOver;

    std::vector<Platform> &platforms;
    std::vector<std::unique_ptr<Enemy>> &enemies;

private:
    void update(float dt);
    void render(float dt);

    void showStartScreen();
    void showGameOver();

    void handlePlatformCollision(float dt);
    void handleGroundCollision();
    void handleCamera(float dt, float &shift);
    void handleShooting(float dt);
    void handleHeroMovement(float dt);
    void handleItemCollisions();
    void handleHeroEnemyCollisions();
    void handleBulletEnemyCollisions();
    void handleAssistPlatform();
    void checkHeroFall();
    void updateEnemies(float dt, float shift);
    void removeDeadEnemies();

    void updateFakePlatforms(float dt);
};
