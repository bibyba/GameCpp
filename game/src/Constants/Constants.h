#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

constexpr float GRAVITY = 1000.f;
constexpr float EPSILON = 5.f;
constexpr float CAMERA_RISE_SPEED = 50.f;
constexpr float CAMERA_FOLLOW_RATIO = 0.4f;
constexpr float INITIAL_BOTTOM_OFFSET = 0.f;
constexpr float GAME_OVER_SLEEP_SECONDS = 2.f;

constexpr float HERO_MOVE_SPEED = 500.f;
constexpr float HERO_JUMP_SPEED = 1200.f;
constexpr float HERO_COLLISION_TRIM = 0.2f;
constexpr float HERO_ORIGIN_SCALE = 0.5f;
constexpr float HERO_HEIGHT_MULTIPLIER = 0.5f;
constexpr int HERO_FRAME_COUNT = 10;
constexpr float HERO_FRAME_TIME = 0.035f;
constexpr float HERO_JUMP_SPIN_SPEED = 0.85f;
constexpr float HERO_FLY_DURATION = 4.f;
constexpr float HERO_FLY_ACCELERATION = -1700.f;
constexpr float HERO_DEATH_ANIM_SPEED = 0.08f;
constexpr int HERO_DEATH_FRAME_COUNT = 6;
constexpr float HERO_SMALL_DURATION = 6.f;
constexpr float HERO_SMALL_SCALE = 0.5f;
constexpr float HERO_SMALL_BULLET_SPEED = 5000.f;
constexpr float HERO_SMALL_BULLET_COOLDOWN = 0.01f;
constexpr float HERO_SHIELD_RADIUS_MULTIPLIER = 0.7f;
constexpr float HERO_SHIELD_OUTLINE_THICKNESS = 3.f;
const sf::Color HERO_SHIELD_COLOR(0, 200, 255, 180);
constexpr float HERO_SHIELD_PULSE_SPEED = 6.f;
constexpr float HERO_SHIELD_SCALE_AMPLITUDE = 0.1f;
constexpr float HERO_SHIELD_ALPHA_BASE = 100.f;
constexpr float HERO_SHIELD_ALPHA_AMPLITUDE = 70.f;
constexpr int HERO_JUMP_FRAME = 2;
constexpr int HERO_ANIM_LINES = 2;
constexpr int HERO_FLY_TEXT_SIZE = 40;
constexpr float HERO_FLY_TEXT_OFFSET_Y = 50.f;
constexpr float HERO_FLY_TEXT_LIFETIME = 2.f;
constexpr float HERO_FLY_TEXT_RISE_SPEED = 80.f;
constexpr float HERO_RESTORE_SCALE_MULTIPLIER = 2.f;

constexpr int PLATFORM_COUNT = 7;
constexpr int PLATFORM_MIN_GAP = 80;
constexpr int PLATFORM_MAX_GAP = 180;
constexpr int PLATFORM_START_OFFSET_Y = 200;
constexpr float PLATFORM_MOVE_SPEED = 200.f;
constexpr int PLATFORM_ITEM_CHANCE_PERCENT = 50;
constexpr int PLATFORM_ITEM_TYPES_COUNT = 3;
constexpr float PLATFORM_ITEM_Y_OFFSET = 5.f;
constexpr int PLATFORM_COIN_COUNT_MIN = 1;
constexpr int PLATFORM_COIN_COUNT_MAX = 5;
constexpr float PLATFORM_COIN_SPACING = 10.f;
constexpr float PLATFORM_ENEMY_Y_OFFSET = 45.f;
constexpr int PLATFORM_ENEMY_TYPE_CHANCE_PERCENT = 50;
constexpr float PLATFORM_ENEMY_BOUND_OFFSET = 50.f;
constexpr int PLATFORM_TYPE_CHANCE_MOVING_PERCENT = 25;
constexpr int PLATFORM_TYPE_CHANCE_ICE_PERCENT = 20;
constexpr int PLATFORM_TYPE_CHANCE_FAKE_PERCENT = 50;
constexpr int PLATFORM_MAX_FIND_TRIES = 500;
constexpr float PLATFORM_MOVING_SPEED_MIN_MULTIPLIER = 0.5f;
constexpr float PLATFORM_MOVING_SPEED_MAX_MULTIPLIER = 2.0f;
constexpr float PLATFORM_AMPLITUDE_MIN_RATIO = 0.30f;
constexpr float PLATFORM_AMPLITUDE_MAX_RATIO = 0.80f;
constexpr int PLATFORM_INITIAL_Y_OFFSET = 400;
constexpr int PLATFORM_ALLOW_FAKE_CHANCE_PERCENT = 50;
constexpr int PLATFORM_ENEMY_CHANCE_PERCENT = 30;
constexpr int PLATFORM_RESPAWN_ENEMY_CHANCE_PERCENT = 60;
constexpr float PLATFORM_FAKE_FRAME_COUNT = 5.f;
constexpr int PLATFORM_FAKE_LAST_FRAME = 4;
constexpr float PLATFORM_BREAK_DELAY = 0.05f;
constexpr int FAKE_PLATFORM_INITIAL_FRAME = 1;
constexpr float ICE_PLATFORM_SPEED_MULTIPLIER = 1.5f;
constexpr float ASSIST_PLATFORM_OFFSET_Y = 5.f;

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

constexpr float ENEMY_WALKING_SPEED = 80.f;
constexpr float ENEMY_FLYING_SPEED = 60.f;
constexpr float ENEMY_ANIM_SPEED = 0.12f;
constexpr int ENEMY_FRAME_COUNT = 11;
constexpr float ENEMY_DEATH_ANIM_SPEED = 0.22f;
constexpr int ENEMY_DEATH_FRAME_COUNT = 6;
constexpr float ENEMY_FLY_AMPLITUDE_MULTIPLIER = 0.2f;
constexpr float ENEMY_FLY_FREQUENCY = 2.f;
constexpr float ENEMY_FLY_FREQUENCY_DIVISOR = 50.f;
constexpr float ENEMY_CAMERA_SHIFT_DIVISOR = 4.f;
constexpr float ENEMY_OFFSCREEN_LEFT_OFFSET = -100.f;
constexpr float ENEMY_OFFSCREEN_RIGHT_OFFSET = 100.f;
constexpr float ENEMY_OFFSCREEN_TOP_OFFSET = -200.f;
constexpr float ENEMY_OFFSCREEN_BOTTOM_OFFSET = 200.f;
constexpr float ENEMY_DEATH_ANIM_MODIFIER = 0.3f;

constexpr int SCORE_TEXT_SIZE = 25;
const sf::Color SCORE_TEXT_COLOR(255, 165, 0);
constexpr float SCORE_TEXT_OFFSET_X = 200.f;
constexpr float SCORE_TEXT_OFFSET_Y = 20.f;
constexpr int FAKE_PLATFORM_SCORE = 100;
constexpr int ENEMY_KILL_SCORE = 50;
constexpr int SCORE_ITEM_VALUE = 100;
constexpr float SCORE_SHIFT_MULTIPLIER = 0.05f;

const sf::Color UI_TITLE_COLOR(255, 165, 0);
constexpr int UI_TITLE_SIZE = 110;
constexpr float UI_TITLE_POSITION_Y_RATIO = 4.f;
constexpr float UI_MENU_START_Y_RATIO = 2.f;
constexpr float UI_MENU_SPACING = 80.f;
constexpr int UI_MENU_ITEM_SIZE = 48;
const sf::Color UI_MENU_ITEM_COLOR = sf::Color::White;
constexpr int GAME_OVER_TEXT_SIZE = 60;
const sf::Color GAME_OVER_TEXT_COLOR = sf::Color::Red;
constexpr int START_SCREEN_TEXT_SIZE = 40;
const sf::Color START_SCREEN_TEXT_COLOR(255, 165, 0);

constexpr int UI_NAME_ENTRY_TITLE_SIZE = 64;
const sf::Color UI_NAME_ENTRY_TITLE_COLOR = UI_TITLE_COLOR;
constexpr float UI_NAME_ENTRY_TITLE_X = 200.f;
constexpr float UI_NAME_ENTRY_TITLE_Y = 150.f;
const sf::Color UI_NAME_ENTRY_PLACE_COLOR = sf::Color::Yellow;
constexpr int UI_NAME_ENTRY_HINT_SIZE = 32;
const sf::Color UI_NAME_ENTRY_HINT_COLOR(200, 200, 200);
constexpr float UI_NAME_ENTRY_HINT_Y = 230.f;
constexpr int UI_NAME_ENTRY_INPUT_SIZE = 48;
const sf::Color UI_NAME_ENTRY_INPUT_COLOR = sf::Color::White;
constexpr float UI_NAME_ENTRY_INPUT_Y = 300.f;
constexpr int UI_NAME_ENTRY_MAX_LENGTH = 12;
constexpr float UI_NAME_ENTRY_CURSOR_BLINK_TIME = 0.5f;

constexpr int UI_RATING_TITLE_SIZE = 72;
const sf::Color UI_RATING_TITLE_COLOR = UI_TITLE_COLOR;
constexpr float UI_RATING_TITLE_Y = 100.f;
constexpr float UI_RATING_START_Y = 200.f;
constexpr float UI_RATING_LINE_HEIGHT = 50.f;
constexpr float UI_RATING_COL_INDEX_RATIO = 0.25f;
constexpr float UI_RATING_COL_NAME_RATIO = 0.35f;
constexpr float UI_RATING_COL_SCORE_RATIO = 0.65f;
constexpr int UI_RATING_ITEM_SIZE = 42;
const sf::Color UI_RATING_ITEM_COLOR(211, 211, 211);
const sf::Color UI_RATING_SCORE_COLOR = UI_TITLE_COLOR;

constexpr int FLOATING_TEXT_SIZE = 30;
constexpr float FLOATING_TEXT_RISE_SPEED = 50.f;
constexpr float FLOATING_TEXT_LIFETIME = 1.f;
constexpr float FLOATING_TEXT_OFFSET_Y = 50.f;
constexpr float FLOATING_TEXT_DEFAULT_LIFETIME = 1.f;
constexpr float FLOATING_TEXT_DEFAULT_RISE_SPEED = 50.f;
const sf::Color FLOATING_TEXT_DEFAULT_COLOR = UI_TITLE_COLOR;

constexpr float TEXT_CENTER_OFFSET = 0.5f;
constexpr float PLATFORM_CENTER_OFFSET = 0.5f;
constexpr float CURSOR_CENTER_OFFSET = 0.5f;

constexpr const char *RATE_PATH = "../../game/assets/rating.txt";
