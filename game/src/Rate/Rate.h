#ifndef RATE_H
#define RATE_H

#include <vector>
#include <string>

struct Player
{
    std::string name;
    int score;
};

class Rate
{
private:
    std::vector<Player> topPlayers;
    const int MAX_SIZE = 15;
    std::string fileName; // ← храним путь

    void sortTop();
    void saveToFile(const std::string &filename);
    void loadFromFile(const std::string &filename);

public:
    explicit Rate(const std::string &filename); // ← путь извне
    ~Rate();

    std::vector<Player> getTopPlayers() const
    {
        return topPlayers;
    }

    int getFuturePlace(int score) const;
    bool isTopScore(int score);
    void addPlayer(const std::string &name, int score);
    void show();
};

#endif

/*
#ifndef RATE_H
#define RATE_H

#include <vector>
#include <string>

struct Player
{
    std::string name;
    int score;
};

class Rate
{
private:
    std::vector<Player> topPlayers;
    const int MAX_SIZE = 15;

    void sortTop();

public:
    Rate();
    ~Rate();

    std::vector<Player> getTopPlayers() const
    {
        return topPlayers;
    }

    int getFuturePlace(int score) const;
    bool isTopScore(int score);
    void addPlayer(const std::string &name, int score);
    void show();
    void saveToFile(const std::string &filename);
    void loadFromFile(const std::string &filename);
};

#endif
*/