#include "GameResources.h"

bool GameResources::loadAll()
{
    if (!font.loadFromFile(pathFont))
        return false;
    if (!background.loadFromFile(pathBackground))
        return false;
    if (!mountain.loadFromFile(pathMountain))
        return false;
    if (!ground.loadFromFile(pathGround))
        return false;
    if (!platform.loadFromFile(pathPlatform))
        return false;
    if (!hero.loadFromFile(pathHero))
        return false;
    if (!movingPlatform.loadFromFile(pathMovingPlatform))
        return false;
    if (!icePlatform.loadFromFile(pathIcePlatform))
        return false;
    if (!fakePlatform.loadFromFile(pathFakePlatform))
        return false;

    if (!assistPlatform.loadFromFile(pathAssistPlatform))
        return false;

    if (!menuBackground.loadFromFile(pathMenuBackground))
        return false;
    if (!heroDeath.loadFromFile(pathheroDeath))
        return false;
    if (!platformMonster.loadFromFile(pathPlatformMonster))
        return false;
    if (!flyMonster.loadFromFile(pathFlyMonster))
        return false;
    if (!enemyDeath.loadFromFile(pathEnemyDeath))
        return false;
    if (!cursor.loadFromFile(pathCursor))
        return false;
    if (!smallItem.loadFromFile(pathsMakeSmall))
        return false;
    if (!flyItem.loadFromFile(pathMakeFly))
        return false;
    if (!coinItem.loadFromFile(pathCoin))
        return false;

    if (!menuMusic.openFromFile(pathMenuMusic))
        return false;
    menuMusic.setLoop(true);
    menuMusic.setVolume(50.f);

    if (!menuSelectBuffer.loadFromFile(pathMenuSelect))
        return false;
    menuSelectSound.setBuffer(menuSelectBuffer);
    menuSelectSound.setVolume(50.f);

    if (!gameJumpBuffer.loadFromFile(pathGameJump))
        return false;
    gameJumpSound.setBuffer(gameJumpBuffer);
    gameJumpSound.setVolume(70.f);

    if (!gameShotBuffer.loadFromFile(pathGameShot))
        return false;
    gameShotSound.setBuffer(gameShotBuffer);
    gameShotSound.setVolume(50.f);

    if (!gameEnemyDieBuffer.loadFromFile(pathEnemyDie))
        return false;
    gameEnemyDieSound.setBuffer(gameEnemyDieBuffer);
    gameEnemyDieSound.setVolume(50.f);

    if (!gameHeroDieBuffer.loadFromFile(pathHeroDie))
        return false;
    gameHeroDieSound.setBuffer(gameHeroDieBuffer);
    gameHeroDieSound.setVolume(50.f);

    if (!gameItemBuffer.loadFromFile(pathItem))
        return false;
    gameItemSound.setBuffer(gameItemBuffer);
    gameItemSound.setVolume(50.f);

    if (!gameTrack1.openFromFile(pathTrack1))
        return false;
    gameTrack1.setLoop(true);
    gameTrack1.setVolume(50.f);
    return true;
}
