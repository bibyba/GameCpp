#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Platform.h"
#include "Constants.h"

class PlatformSystem
{
private:
    std::vector<Platform> plats;

public:
    const std::vector<Platform> &getAll() const { return plats; }
    std::vector<Platform> &getAll() { return plats; }

    void create(const sf::Sprite &proto, int W, int H);
    void update(float shift, int W, int H);
};