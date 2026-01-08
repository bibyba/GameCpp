#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "Platform.h"
#include "Constants.h"
#include "Enemy.h"
#include <memory>
#include "GameResources.h"
#include "Item.h"

class PlatformSystem
{
public:
    enum Type
    {
        Normal,
        Moving,
        Ice,
        Fake,
        Assist
    };

    const std::vector<std::unique_ptr<Enemy>> &getEnemies() const { return enemies; }
    std::vector<std::unique_ptr<Enemy>> &getEnemies() { return enemies; }
    std::vector<Item> &getItems() { return items; }
    std::vector<Item> items;
    sf::Vector2f getPlatformSize() const;

private:
    std::vector<Platform> plats;
    std::vector<std::unique_ptr<Enemy>> enemies;

    sf::Sprite proto;
    sf::Sprite movingProto;
    sf::Sprite iceProto;
    sf::Sprite fakeProto;
    sf::Sprite assistProto;

public:
    const std::vector<Platform> &getAll() const { return plats; }
    std::vector<Platform> &getPlatforms() { return plats; }

    void createItemOnPlatform(const Platform &plat, GameResources &resources);
    void createEnemyOnPlatform(const Platform &plat, GameResources &resources);
    void create(const sf::Sprite &proto,
                const sf::Sprite &movingProto,
                const sf::Sprite &iceProto,
                const sf::Sprite &fakeProto,
                const sf::Sprite &assistProto,
                int W,
                int H,
                GameResources &resources);

    void respawnPlatform(Platform &p, int W, GameResources &resources);
    void update(float shift, int W, int H, float dt, float speed, GameResources &resources);
    Platform &createPlatform(float x, float y, Type type, int W);

private:
    bool checkCollision(float x, float y, float w, float h, const std::vector<Platform> &plats);
    Type chooseType(bool allowFake, bool fakeExists);
    float findFreeX(float y, float w, float h, int W);
    void initPlatform(Platform &p, Type type, float x, float y, int W);
};