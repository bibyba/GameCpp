#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Platform.h"
#include "Constants.h"

class PlatformSystem
{
public:
    enum Type
    {
        Normal,
        Moving,
        Ice,
        Fake
    };

private:
    std::vector<Platform> plats;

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
    bool checkCollision(float x, float y, float w, float h, const std::vector<Platform> &plats);
    Type chooseType(bool allowFake, bool fakeExists);
    float findFreeX(float y, float w, float h, int W);
    void initPlatform(Platform &p, Type type, float x, float y, int W);
};
