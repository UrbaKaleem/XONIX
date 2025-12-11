#include "PowerupDisplay.h"

PowerupDisplay::PowerupDisplay(sf::RenderWindow& win, sf::Font& f, int amt)
: window(win), font(f), amount(amt)
{
}

void PowerupDisplay::run() {
    sf::Text text;
    text.setFont(font);
    text.setCharacterSize(50);
    text.setString("Power-Ups: " + std::to_string(amount));
    text.setPosition(200, 300);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::MouseButtonPressed)
                return; // exit view
        }

        window.clear(sf::Color(20,20,20));
        window.draw(text);
        window.display();
    }
}
