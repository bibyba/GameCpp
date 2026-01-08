#include <SFML/Graphics.hpp>
#include "game.h"
#include "GameResources.h"
#include "Rate.h"
#include "UI.h"
#include "Constants.h"
#include <SFML/Audio.hpp>

int main()
{
    GameResources resources;
    if (!resources.loadAll())
        return -1;

    resources.menuMusic.setLoop(true);
    resources.menuMusic.setVolume(50.f);
    resources.menuMusic.play();

    sf::VideoMode mode = sf::VideoMode::getDesktopMode();
    sf::RenderWindow window(mode, "Game", sf::Style::Fullscreen);
    Rate rate(RATE_PATH);

    bool running = true;

    while (running && window.isOpen())
    {
        int choice = runMenu(window, resources.menuBackground, resources.font, resources.menuSelectSound);

        if (choice == 0)
        {
            resources.menuMusic.stop();

            Game game(window, resources);
            int finalScore = game.run();

            if (finalScore < 0)
            {

                resources.menuMusic.play();
                continue;
            }

            if (rate.isTopScore(finalScore))
            {
                std::string name = enterPlayerName(window, resources.font, rate, finalScore);
                if (name != "")
                {
                    rate.addPlayer(name, finalScore);
                }
            }

            resources.menuMusic.play();
        }
        else if (choice == 1)
        {
            showRating(window, resources.font, rate);
        }
        else if (choice == 2)
        {
            running = false;
        }
    }

    window.close();
    return 0;
}