#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Platform.h"
#include "Constants.h"

class PlatformSystem
{
private:
    std::vector<Platform> plats;

    // Прототипы платформ
    sf::Sprite proto;
    sf::Sprite movingProto;
    sf::Sprite iceProto;
    sf::Sprite fakeProto;

public:
    const std::vector<Platform> &getAll() const { return plats; }
    std::vector<Platform> &getAll() { return plats; }

    void create(const sf::Sprite &proto,
                const sf::Sprite &movingProto,
                const sf::Sprite &iceProto,
                const sf::Sprite &fakeProto,
                int W,
                int H);

    void respawnPlatform(Platform &p, int W);
    void update(float shift, int W, int H, float dt, float speed);

private:
    // <<< Добавляем эту строку
    bool checkCollision(float x, float y, float w, float h, const std::vector<Platform> &plats);
};
