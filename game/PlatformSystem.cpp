#include "PlatformSystem.h"
#include "Constants.h"
#include <cstdlib>

void PlatformSystem::create(const sf::Sprite &proto, const sf::Sprite &movingProto, int W, int H)
{
    plats.clear();
    plats.reserve(PLATFORM_COUNT);

    float pW = proto.getGlobalBounds().width;

    int y = H - PLATFORM_START_OFFSET_Y;
    int movingCount = 0;

    for (int i = 0; i < PLATFORM_COUNT; i++)
    {
        float px = float(std::rand() % int(W - pW));
        bool isMoving = false;

        if (movingCount < 3 && (std::rand() % (PLATFORM_COUNT - i) < (3 - movingCount)))
        {
            isMoving = true;
            movingCount++;
        }

        Platform p;
        if (isMoving)
            p.init(movingProto, px, float(y), true, 100.f); // скорость по X = 1
        else
            p.init(proto, px, float(y));

        plats.push_back(p);

        int gap = PLATFORM_MIN_GAP + std::rand() % (PLATFORM_MAX_GAP - PLATFORM_MIN_GAP + 1);
        y -= gap;
        if (y < 0)
            y = 0;
    }
}

void PlatformSystem::update(float shift, int W, int H, float dt)
{
    for (auto &p : plats)
    {
        // сдвиг по Y (камера)
        p.y += shift;
        if (p.y > H)
        {
            float pW = p.w;
            p.y = -p.h;
            p.x = float(std::rand() % int(W - pW));
        }

        // движение по X (движущиеся платформы)
        p.dxFrame = 0.f; // новое поле в Platform для смещения за кадр
        if (p.moving)
        {
            p.dxFrame = 5 * p.dx * dt; // реальное смещение за кадр
            p.x += p.dxFrame;

            if (p.x < 0)
            {
                p.x = 0;
                p.dx = -p.dx;
            }
            else if (p.x + p.w > W)
            {
                p.x = W - p.w;
                p.dx = -p.dx;
            }
        }

        p.sprite.setPosition(p.x, p.y);
    }
}
