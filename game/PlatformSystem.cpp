#include "PlatformSystem.h"
#include "Constants.h"
#include <cstdlib>

void PlatformSystem::create(const sf::Sprite &proto, int W, int H)
{
    plats.clear();
    plats.reserve(PLATFORM_COUNT);

    float pW = proto.getGlobalBounds().width;
    float pH = proto.getGlobalBounds().height;

    int y = H - PLATFORM_START_OFFSET_Y;

    for (int i = 0; i < PLATFORM_COUNT; i++)
    {
        float px = float(std::rand() % int(W - pW));

        Platform p;
        p.init(proto, px, float(y));
        plats.push_back(p);

        int gap = PLATFORM_MIN_GAP +
                  std::rand() % (PLATFORM_MAX_GAP - PLATFORM_MIN_GAP + 1);

        y -= gap;
        if (y < 0)
            y = 0;
    }
}

void PlatformSystem::update(float shift, int W, int H)
{
    for (auto &p : plats)
    {
        p.y += shift;

        if (p.y > H)
        {
            float pW = p.w;
            p.y = -p.h;
            p.x = float(std::rand() % int(W - pW));
        }

        p.sprite.setPosition(p.x, p.y);
    }
}