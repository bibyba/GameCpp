#include "Rate.h"
#include <iostream>
#include <fstream>
#include <algorithm>

void Rate::sortTop()
{
    std::sort(topPlayers.begin(), topPlayers.end(),
              [](const Player &a, const Player &b)
              {
                  return a.score > b.score;
              });

    if (topPlayers.size() > MAX_SIZE)
        topPlayers.resize(MAX_SIZE);
}

Rate::Rate(const std::string &filename)
    : fileName(filename)
{
    loadFromFile(fileName);
}

Rate::~Rate()
{
    saveToFile(fileName);
}

int Rate::getFuturePlace(int score) const
{
    int place = 1;

    for (const auto &p : topPlayers)
    {
        if (p.score > score)
            place++;
        else
            break;
    }

    if (place > MAX_SIZE)
        return -1;

    return place;
}

bool Rate::isTopScore(int score)
{
    if (topPlayers.size() < MAX_SIZE)
        return true;

    return score > topPlayers.back().score;
}

void Rate::addPlayer(const std::string &name, int score)
{
    topPlayers.push_back({name, score});
    sortTop();
}

void Rate::show()
{
    std::cout << "----- TOP " << MAX_SIZE << " -----\n";
    for (size_t i = 0; i < topPlayers.size(); ++i)
    {
        std::cout << i + 1 << ". "
                  << topPlayers[i].name
                  << " - "
                  << topPlayers[i].score
                  << "\n";
    }
    std::cout << "------------------\n";
}

void Rate::saveToFile(const std::string &filename)
{
    std::ofstream file(filename);
    if (!file)
        return;

    for (auto &p : topPlayers)
    {
        file << p.name << " " << p.score << "\n";
    }
}

void Rate::loadFromFile(const std::string &filename)
{
    topPlayers.clear();

    std::ifstream file(filename);
    if (!file)
        return;

    Player p;
    while (file >> p.name >> p.score)
    {
        topPlayers.push_back(p);
    }

    sortTop();
}

/*
#include "Rate.h"
#include <iostream>
#include <fstream>
#include <algorithm>

void Rate::sortTop()
{
    std::sort(topPlayers.begin(), topPlayers.end(), [](const Player &a, const Player &b)
              { return a.score > b.score; });
    if (topPlayers.size() > MAX_SIZE)
        topPlayers.resize(MAX_SIZE);
}

Rate::Rate()
{
    loadFromFile("C:/CppCourse/game/game/assets/rating.txt");
}

Rate::~Rate()
{
    saveToFile("C:/CppCourse/game/game/assets/rating.txt");
}

int Rate::getFuturePlace(int score) const
{
    int place = 1;

    for (const auto &p : topPlayers)
    {
        if (p.score > score)
            place++;
        else
            break;
    }

    if (place > MAX_SIZE)
        return -1;

    return place;
}

bool Rate::isTopScore(int score)
{
    if (topPlayers.size() < MAX_SIZE)
        return true;
    return score > topPlayers.back().score;
}

void Rate::addPlayer(const std::string &name, int score)
{
    topPlayers.push_back({name, score});
    sortTop();
}

void Rate::show()
{
    std::cout << "----- TOP " << MAX_SIZE << " -----\n";
    for (size_t i = 0; i < topPlayers.size(); ++i)
    {
        std::cout << i + 1 << ". " << topPlayers[i].name << " - " << topPlayers[i].score << "\n";
    }
    std::cout << "------------------\n";
}

void Rate::saveToFile(const std::string &filename)
{
    std::ofstream file(filename);
    for (auto &p : topPlayers)
    {
        file << p.name << " " << p.score << "\n";
    }
}

void Rate::loadFromFile(const std::string &filename)
{
    topPlayers.clear();
    std::ifstream file(filename);
    if (!file)
        return;

    Player p;
    while (file >> p.name >> p.score)
    {
        topPlayers.push_back(p);
    }
    sortTop();
}
*/