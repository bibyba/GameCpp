#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

constexpr int PLATFORM_COUNT = 7;
constexpr int PLATFORM_MIN_GAP = 80;
constexpr int PLATFORM_MAX_GAP = 180;
constexpr int PLATFORM_START_OFFSET_Y = 200;

constexpr float CAMERA_RISE_SPEED = 50.f;
constexpr float HERO_MOVE_SPEED = 500.f;
constexpr float PLATFORM_MOVE_SPEED = 200.f;
constexpr float HERO_JUMP_SPEED = 1200.f;
constexpr float HERO_COLLISION_TRIM = 0.2f;
constexpr float HERO_ORIGIN_SCALE = 0.5f;

constexpr float BULLET_RADIUS = 12.f;
constexpr float BULLET_SPEED = 2200.f;

constexpr float BULLET_SHOOT_COOLDOWN = 0.2f;
const sf::Vector2f BULLET_DEFAULT_DIR{0.f, -1.f};

constexpr float DIAGONAL = 0.70710678f;
const std::vector<sf::Vector2f> FIXED_DIRECTIONS = {
    {0.f, -1.f},
    {-DIAGONAL, -DIAGONAL},
    {DIAGONAL, -DIAGONAL},
    {-1.f, 0.f},
    {1.f, 0.f}};

constexpr float GRAVITY = 1000.f;

constexpr float EPSILON = 5.f;

constexpr int SCORE_TEXT_SIZE = 25;
const sf::Color SCORE_TEXT_COLOR(255, 165, 0);
constexpr float SCORE_TEXT_OFFSET_X = 200.f;
constexpr float SCORE_TEXT_OFFSET_Y = 20.f;

constexpr int GAME_OVER_TEXT_SIZE = 60;
const sf::Color GAME_OVER_TEXT_COLOR = sf::Color::Red;

constexpr float CAMERA_FOLLOW_RATIO = 0.4f;

constexpr float INITIAL_BOTTOM_OFFSET = 0.f;

constexpr const char *RATE_PATH = "C:/CppCourse/game/game/assets/rating.txt";
