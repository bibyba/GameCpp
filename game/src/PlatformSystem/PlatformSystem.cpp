
#include "PlatformSystem.h"
#include "Constants.h"
#include <cstdlib>
#include <iostream>
#include "GameResources.h"

sf::Vector2f PlatformSystem::getPlatformSize() const
{
    return {
        proto.getGlobalBounds().width,
        proto.getGlobalBounds().height};
}

Platform &PlatformSystem::createPlatform(
    float x,
    float y,
    Type type,
    int W)
{
    Platform p;
    initPlatform(p, type, x, y, W);
    plats.push_back(p);
    return plats.back();
}

void PlatformSystem::createItemOnPlatform(const Platform &plat, GameResources &resources)
{
    if (plat.moving || plat.fake || plat.ice)
        return;

    int chance = std::rand() % 100;
    if (chance >= 50)
        return;

    ItemType type;
    int r = std::rand() % 3;
    if (r == 0)
        type = ItemType::Small;
    else if (r == 1)
        type = ItemType::Fly;
    else
        type = ItemType::Score;

    sf::Sprite sprite;
    switch (type)
    {
    case ItemType::Small:
        sprite.setTexture(resources.smallItem);
        break;
    case ItemType::Fly:
        sprite.setTexture(resources.flyItem);
        break;
    case ItemType::Score:
        sprite.setTexture(resources.coinItem);
        break;
    }

    float itemY = plat.y - sprite.getGlobalBounds().height / 2 - 5.f;
    float itemX = plat.x + plat.w / 2.f;

    if (type == ItemType::Score)
    {
        int coinCount = std::rand() % 5 + 1;

        float coinWidth = sprite.getGlobalBounds().width;

        float spacing = 10.f;

        for (int i = 0; i < coinCount; ++i)
        {
            sf::Sprite newCoinSprite = sprite;
            float offsetX = (i - coinCount / 2) * (coinWidth + spacing);
            float itemX = plat.x + plat.w / 2.f + offsetX;
            items.emplace_back(type, newCoinSprite, itemX, itemY);
        }
    }
    else
    {
        items.emplace_back(type, sprite, itemX, itemY);
    }
}

void PlatformSystem::createEnemyOnPlatform(const Platform &plat, GameResources &resources)
{
    auto e = std::make_unique<Enemy>(resources);

    float startX = plat.x + plat.w / 2.f;
    float startY = plat.y - plat.h + 45.f;
    float leftBound = plat.x;
    float rightBound = plat.x + plat.w;

    EnemyType type = (std::rand() % 100 < 50) ? EnemyType::Walking : EnemyType::Flying;

    float topBound = startY - 50.f;
    float bottomBound = startY + 50.f;

    if (type == EnemyType::Walking)
    {
        if (e->load(startX, startY, leftBound, rightBound, type))
        {
            enemies.push_back(std::move(e));
        }
    }
    else if (type == EnemyType::Flying)
    {
        if (e->load(startX, startY, leftBound, rightBound, type, topBound, bottomBound))
        {
            enemies.push_back(std::move(e));
        }
    }
}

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

    case Assist:
        p.init(assistProto, x, y);
        // p.assist = true;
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
                            const sf::Sprite &assistProto,
                            int W,
                            int H,
                            GameResources &resources)
{
    this->proto = proto;
    this->movingProto = movingProto;
    this->iceProto = iceProto;
    this->fakeProto = fakeProto;
    this->assistProto = assistProto;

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

    for (auto &p : plats)
    {
        if (!p.moving && !p.fake && !p.ice)
        {
            int r = std::rand() % 100;
            if (r < 30)
            {
                createEnemyOnPlatform(p, resources);
            }
            createItemOnPlatform(p, resources);
        }
    }
}

void PlatformSystem::respawnPlatform(Platform &p, int W, GameResources &resources)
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

    if (!p.moving && !p.fake && !p.ice)
    {
        int r = std::rand() % 100;
        if (r < 60)
        {
            createEnemyOnPlatform(p, resources);
        }
        createItemOnPlatform(p, resources);
    }
}

void PlatformSystem::update(float shift, int W, int H, float dt, float speed, GameResources &resources)
{
    for (auto &p : plats)
    {
        p.y += shift;

        if (p.y > H)
        {
            p.y = -p.h;
            respawnPlatform(p, W, resources);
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

    for (auto &item : items)
    {
        item.y += shift;
        item.sprite.setPosition(item.x, item.y);
    }
}