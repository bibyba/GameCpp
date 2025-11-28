#include "PlatformSystem.h"
#include "Constants.h"
#include <cstdlib>
#include <iostream>

// Проверка пересечения платформ
bool PlatformSystem::checkCollision(float x, float y, float w, float h, const std::vector<Platform> &plats)
{
    for (const auto &p : plats)
    {
        if (y + h >= p.y && y <= p.y + p.h)
        { // пересечение по Y
            if (x + w >= p.x && x <= p.x + p.w)
            { // пересечение по X
                return true;
            }
        }
    }
    return false;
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

    float pW = proto.getGlobalBounds().width;
    float pH = proto.getGlobalBounds().height;
    int firstPlatformMinOffset = 400;
    int y = H - firstPlatformMinOffset;

    float movingProbability = 25.f;
    float iceProbability = 20.f;
    float fakeProbability = 20.f;

    int createdMoving = 0;
    int createdIce = 0;
    int createdFake = 0;
    bool fakeExists = false;

    for (int i = 0; i < PLATFORM_COUNT; i++)
    {
        bool isMoving = false, isIce = false, isFake = false;

        // Определяем тип платформы
        if ((std::rand() % 100) < movingProbability)
        {
            isMoving = true;
            createdMoving++;
        }
        else if ((std::rand() % 100) < iceProbability)
        {
            isIce = true;
            createdIce++;
        }
        else if (!fakeExists && (std::rand() % 100) < fakeProbability)
        {
            isFake = true;
            createdFake++;
            fakeExists = true; // максимум одна фейковая
        }

        // Генерация X-позиции с проверкой коллизий
        float px;
        int attempts = 0;
        do
        {
            px = float(std::rand() % int(W - pW));
            attempts++;
        } while (checkCollision(px, y, pW, pH, plats) && attempts < 100);

        // Создаём платформу
        Platform p;
        if (isMoving)
        {
            p.init(movingProto, px, float(y), true, 0.f, false, false);
            p.directionX = (std::rand() % 2) ? 1 : -1;
            p.dx = PLATFORM_MOVE_SPEED * (0.5f + (std::rand() % 151) / 100.f);
            p.minX = 0.f;
            p.maxX = float(W - p.w);
        }
        else if (isIce)
            p.init(iceProto, px, float(y), false, 0.f, true, false);
        else if (isFake)
            p.init(fakeProto, px, float(y), false, 0.f, false, true);
        else
            p.init(proto, px, float(y));

        plats.push_back(p);

        // Смещение по Y с гарантированным минимумом
        int gap = PLATFORM_MIN_GAP + std::rand() % (PLATFORM_MAX_GAP - PLATFORM_MIN_GAP + 1);
        y -= gap;
        if (y < 0)
            y = 0;
    }
}

void PlatformSystem::respawnPlatform(Platform &p, int W)
{
    float pW = proto.getGlobalBounds().width;
    float pH = proto.getGlobalBounds().height;

    bool isMoving = false, isIce = false, isFake = false;

    // Определяем тип платформы
    float movingProbability = 25.f;
    float iceProbability = 20.f;
    float fakeProbability = 20.f;

    // Проверяем, есть ли уже фейковая платформа
    bool fakeExists = false;
    for (auto &pl : plats)
        if (pl.fake)
            fakeExists = true;

    int randValue = std::rand() % 100;
    if (randValue < movingProbability)
        isMoving = true;
    else if (randValue < movingProbability + iceProbability)
        isIce = true;
    else if (!fakeExists && randValue < movingProbability + iceProbability + fakeProbability)
        isFake = true;

    // Генерация X-позиции с проверкой коллизий
    float px;
    int attempts = 0;
    do
    {
        px = float(std::rand() % int(W - pW));
        attempts++;
    } while (checkCollision(px, p.y, pW, pH, plats) && attempts < 100);

    if (isMoving)
    {
        p.init(movingProto, px, p.y, true, 0.f, false, false);
        p.directionX = (std::rand() % 2) ? 1 : -1;
        p.dx = PLATFORM_MOVE_SPEED * (0.5f + (std::rand() % 151) / 100.f);

        float minAmplitude = W * 0.2f;
        float maxAmplitude = W * 0.5f;
        float amplitude = minAmplitude + static_cast<float>(std::rand()) / RAND_MAX * (maxAmplitude - minAmplitude);
        float offset = static_cast<float>(std::rand()) / RAND_MAX * (W - amplitude - p.w);
        p.minX = offset;
        p.maxX = offset + amplitude;
    }
    else if (isIce)
        p.init(iceProto, px, p.y, false, 0.f, true, false);
    else if (isFake)
        p.init(fakeProto, px, p.y, false, 0.f, false, true);
    else
        p.init(proto, px, p.y);
}

/*

void PlatformSystem::create(const sf::Sprite &proto,
                            const sf::Sprite &movingProto,
                            const sf::Sprite &iceProto,
                            const sf::Sprite &fakeProto,
                            int W,
                            int H)
{
    // Сохраняем прототипы
    this->proto = proto;
    this->movingProto = movingProto;
    this->iceProto = iceProto;
    this->fakeProto = fakeProto;

    plats.clear();
    plats.reserve(PLATFORM_COUNT);

    float pW = proto.getGlobalBounds().width;
    int firstPlatformMinOffset = 400; // первая платформа выше 100 пикселей от низа
    int y = H - firstPlatformMinOffset;

    // Вероятности появления
    float movingProbability = 25.f;
    float iceProbability = 20.f;
    float fakeProbability = 20.f;

    // Гарантированные минимумы
    int minMovingPlatforms = 3, createdMoving = 0;
    int minIcePlatforms = 2, createdIce = 0;
    int minFakePlatforms = 2, createdFake = 0;
    int consecutiveMoving = 0;

    for (int i = 0; i < PLATFORM_COUNT; i++)
    {
        float px = float(std::rand() % int(W - pW));
        bool isMoving = false, isIce = false, isFake = false;

        // Движущиеся платформы
        if (PLATFORM_COUNT - i <= minMovingPlatforms - createdMoving ||
            (consecutiveMoving < 1 && (std::rand() % 100) < movingProbability))
        {
            isMoving = true;
            createdMoving++;
            consecutiveMoving++;
        }
        else
            consecutiveMoving = 0;

        // Ледяные платформы
        if (!isMoving)
        {
            if (PLATFORM_COUNT - i <= minIcePlatforms - createdIce || (std::rand() % 100) < iceProbability)
            {
                isIce = true;
                createdIce++;
            }
        }

        // Фейковые платформы
        if (!isMoving && !isIce)
        {
            if (PLATFORM_COUNT - i <= minFakePlatforms - createdFake || (std::rand() % 100) < fakeProbability)
            {
                isFake = true;
                createdFake++;
            }
        }

        // Создаём платформу
        Platform p;
        if (isMoving)
        {
            p.init(movingProto, px, float(y), true, 0.f, false, false);
            p.directionX = (std::rand() % 2) ? 1 : -1;
            p.dx = PLATFORM_MOVE_SPEED * (0.5f + (std::rand() % 151) / 100.f);
            p.minX = 0.f;
            p.maxX = float(W - p.w);
        }
        else if (isIce)
            p.init(iceProto, px, float(y), false, 0.f, true, false);
        else if (isFake)
            p.init(fakeProto, px, float(y), false, 0.f, false, true);
        else
            p.init(proto, px, float(y));

        plats.push_back(p);

        // Смещение по Y
        int gap = PLATFORM_MIN_GAP + std::rand() % (PLATFORM_MAX_GAP - PLATFORM_MIN_GAP + 1);
        y -= gap;
        if (y < 0)
            y = 0;
    }
}

void PlatformSystem::respawnPlatform(Platform &p, int W)
{
    float pW = proto.getGlobalBounds().width;
    float px = float(std::rand() % int(W - pW));

    // Вероятности
    float movingProbability = 25.f;
    float iceProbability = 20.f;
    float fakeProbability = 20.f;

    bool isMoving = false, isIce = false, isFake = false;

    // Выбираем тип платформы
    int randValue = std::rand() % 100;
    if (randValue < movingProbability)
        isMoving = true;
    else if (randValue < movingProbability + iceProbability)
        isIce = true;
    else if (randValue < movingProbability + iceProbability + fakeProbability)
        isFake = true;

    if (isMoving)
    {
        p.init(movingProto, px, p.y, true, 0.f, false, false);
        p.directionX = (std::rand() % 2) ? 1 : -1;
        p.dx = PLATFORM_MOVE_SPEED * (0.5f + (std::rand() % 151) / 100.f);
        p.minX = 0.f;
        p.maxX = float(W - p.w);
    }

    if (isMoving)
    {
        p.init(movingProto, px, p.y, true, 0.f, false, false);
        p.directionX = (std::rand() % 2) ? 1 : -1;
        p.dx = PLATFORM_MOVE_SPEED * (0.5f + (std::rand() % 151) / 100.f);

        // Минимальная амплитуда (чтобы платформа не стояла на месте)
        float minAmplitude = W * 0.2f; // минимум 20% ширины экрана
        float maxAmplitude = W * 0.5f; // максимум 50% ширины экрана

        float amplitude = minAmplitude + static_cast<float>(std::rand()) / RAND_MAX * (maxAmplitude - minAmplitude);

        // Случайное смещение, чтобы платформа могла быть где угодно
        float offset = static_cast<float>(std::rand()) / RAND_MAX * (W - amplitude - p.w);

        p.minX = offset;
        p.maxX = offset + amplitude;
    }
    else if (isIce)
        p.init(iceProto, px, p.y, false, 0.f, true, false);
    else if (isFake)
        p.init(fakeProto, px, p.y, false, 0.f, false, true);
    else
        p.init(proto, px, p.y);
}

*/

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
            else if (p.x > p.maxX)
            {
                p.x = p.maxX;
                p.directionX = -1;
            }
        }

        p.sprite.setPosition(p.x, p.y);
    }
}
