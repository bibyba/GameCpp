#include "StartScreen.h"

void showStartScreen(sf::RenderWindow &window, Hero &hero,
                     sf::Sprite &background, sf::Sprite &sBottom,
                     float bottomBaseY, float bottomOffset,
                     std::vector<Platform> &plats, const sf::Font &font,
                     int W, int H)
{
    window.clear();
    window.draw(background);

    // Земля
    sBottom.setTextureRect(sf::IntRect(
        0, 0,
        sBottom.getTexture()->getSize().x,
        sBottom.getTexture()->getSize().y - int(bottomOffset)));
    sBottom.setPosition(0, bottomBaseY + bottomOffset);
    window.draw(sBottom);

    // Платформы
    for (Platform &p : plats)
        window.draw(p.sprite);

    // Герой
    hero.draw(window);

    // Текст "Press W to start"
    sf::Text startText("Press W to start", font, 40);
    startText.setFillColor(sf::Color(255, 165, 0));
    startText.setPosition(W / 2.f - startText.getLocalBounds().width / 2.f,
                          H / 2.f - startText.getLocalBounds().height / 2.f);
    window.draw(startText);

    window.display();
}
