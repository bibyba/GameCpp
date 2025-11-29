#include "PlatformSystem.h"
#include "Constants.h"
#include <cstdlib>
#include <iostream>

#include "PlatformSystem.h"
#include "Constants.h"
#include <cstdlib>

static float frand(float a, float b)
{
    return a + static_cast<float>(std::rand()) / RAND_MAX * (b - a);
}

bool PlatformSystem::checkCollision(float x, float y, float w, float h, const std::vector<Platform> &plats)
{
    for (const auto &p : plats)
        if (!(x + w < p.x || x > p.x + p.w || y + h < p.y || y > p.y + p.h))
            return true;

    return false;
}

PlatformSystem::Type PlatformSystem::chooseType(bool allowFake, bool fakeExists)
{
    int r = std::rand() % 100;

    if (r < 25)
        return Moving;
    if (r < 25 + 20)
        return Ice;
    if (allowFake && !fakeExists && r < 25 + 20 + 50)
        return Fake;

    return Normal;
}

float PlatformSystem::findFreeX(float y, float w, float h, int W)
{
    float x;
    int tries = 0;

    do
    {
        x = float(std::rand() % int(W - w));
        tries++;
    } while (checkCollision(x, y, w, h, plats) && tries < 500);

    return x;
}

void PlatformSystem::initPlatform(Platform &p, Type type, float x, float y, int W)
{
    switch (type)
    {
    case Moving:
    {
        p.init(movingProto, x, y, true);

        p.directionX = (std::rand() % 2) ? 1 : -1;

        p.dx = PLATFORM_MOVE_SPEED * frand(0.5f, 2.0f);

        float minAmp = W * 0.30f;
        float maxAmp = W * 0.80f;
        float amp = frand(minAmp, maxAmp);

        float start = frand(0.f, W - amp - p.w);

        p.minX = start;
        p.maxX = start + amp;
    }
    break;

    case Ice:
        p.init(iceProto, x, y, false, 0.f, true);
        break;

    case Fake:
        p.init(fakeProto, x, y, false, 0.f, false, true);
        break;

    default:
        p.init(proto, x, y);
        break;
    }
}

void PlatformSystem::create(const sf::Sprite &proto,
                            const sf::Sprite &movingProto,
                            const sf::Sprite &iceProto,
                            const sf::Sprite &fakeProto,
                            int W,
                            int H)
{
    this->proto = proto;
    this->movingProto = movingProto;
    this->iceProto = iceProto;
    this->fakeProto = fakeProto;

    plats.clear();
    plats.reserve(PLATFORM_COUNT);

    float w = proto.getGlobalBounds().width;
    float h = proto.getGlobalBounds().height;

    int y = H - 400;

    bool allowFake = (std::rand() % 100) < 50;
    bool fakeExists = false;

    for (int i = 0; i < PLATFORM_COUNT; i++)
    {
        Type type = chooseType(allowFake, fakeExists);
        if (type == Fake)
            fakeExists = true;

        float px = findFreeX(y, w, h, W);

        Platform p;
        initPlatform(p, type, px, float(y), W);

        plats.push_back(p);

        y -= PLATFORM_MIN_GAP + std::rand() % (PLATFORM_MAX_GAP - PLATFORM_MIN_GAP + 1);
        if (y < 0)
            y = 0;
    }
}

void PlatformSystem::respawnPlatform(Platform &p, int W)
{
    float w = proto.getGlobalBounds().width;
    float h = proto.getGlobalBounds().height;

    bool fakeExists = false;
    for (auto &pl : plats)
        if (pl.fake)
            fakeExists = true;

    bool allowFake = (std::rand() % 100) < 50;

    Type type = chooseType(allowFake, fakeExists);

    float px = findFreeX(p.y, w, h, W);

    initPlatform(p, type, px, p.y, W);
}

void PlatformSystem::update(float shift, int W, int H, float dt, float speed)
{
    for (auto &p : plats)
    {
        p.y += shift;

        if (p.y > H)
        {
            p.y = -p.h;
            respawnPlatform(p, W);
        }

        if (p.moving)
        {
            p.x += p.dx * p.directionX * dt;

            if (p.x < p.minX)
            {
                p.x = p.minX;
                p.directionX = 1;
            }
            if (p.x > p.maxX)
            {
                p.x = p.maxX;
                p.directionX = -1;
            }
        }

        p.sprite.setPosition(p.x, p.y);
    }
}
