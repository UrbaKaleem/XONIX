#ifndef POWERUP_DISPLAY_H
#define POWERUP_DISPLAY_H

#include <SFML/Graphics.hpp>
#include <string>

class PowerupDisplay {
public:
    PowerupDisplay(sf::RenderWindow& win, sf::Font& f, int amount);
    void run();

private:
    sf::RenderWindow& window;
    sf::Font& font;

    int amount;
};

#endif
