#include "GameResources.h"

bool GameResources::loadAll()
{
    if (!font.loadFromFile(pathFont))
        return false;
    if (!background.loadFromFile(pathBackground))
        return false;
    if (!ground.loadFromFile(pathGround))
        return false;
    if (!platform.loadFromFile(pathPlatform))
        return false;
    if (!hero.loadFromFile(pathHero))
        return false;
    if (!movingPlatform.loadFromFile(pathMovingPlatform))
        return false;

    return true;
}
