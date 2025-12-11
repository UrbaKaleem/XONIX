#ifndef MAIN_MENU_GUI_H
#define MAIN_MENU_GUI_H

#include <SFML/Graphics.hpp>
#include <iostream>

class MainMenuGUI {
private:
    sf::RenderWindow& window;
    sf::Font& font;

    sf::RectangleShape newGameBtn;
    sf::Text newGameTxt;

    sf::RectangleShape loadGameBtn;
    sf::Text loadGameTxt;

    sf::RectangleShape backBtn;
    sf::Text backTxt;

public:
    MainMenuGUI(sf::RenderWindow& win, sf::Font& f)
        : window(win), font(f)
    {
        setupUI();
    }

    void setupUI() {
        float w = 300, h = 70;

        // ===== NEW GAME BUTTON =====
        newGameBtn.setSize({ w, h });
        newGameBtn.setPosition(300, 200);
        newGameBtn.setFillColor(sf::Color(70, 130, 180));
        newGameBtn.setOutlineThickness(3);
        newGameBtn.setOutlineColor(sf::Color(40, 80, 130));

        newGameTxt.setFont(font);
        newGameTxt.setString("NEW GAME");
        newGameTxt.setCharacterSize(28);
        newGameTxt.setStyle(sf::Text::Bold);
        newGameTxt.setFillColor(sf::Color::White);

        sf::FloatRect t = newGameTxt.getLocalBounds();
        newGameTxt.setOrigin(t.left + t.width / 2, t.top + t.height / 2);
        newGameTxt.setPosition(450, 235);

        // ===== LOAD GAME BUTTON =====
        loadGameBtn.setSize({ w, h });
        loadGameBtn.setPosition(300, 300);
        loadGameBtn.setFillColor(sf::Color(70, 130, 180));
        loadGameBtn.setOutlineThickness(3);

        loadGameTxt = newGameTxt;
        loadGameTxt.setString("LOAD GAME");
        loadGameTxt.setPosition(450, 335);

        // ===== BACK BUTTON =====
        backBtn.setSize({ w, h });
        backBtn.setPosition(300, 400);
        backBtn.setFillColor(sf::Color(150, 50, 50));
        backBtn.setOutlineThickness(3);

        backTxt = newGameTxt;
        backTxt.setString("BACK");
        backTxt.setPosition(450, 435);
    }

    // Return values:
    // 1 = New Game
    // 2 = Load Game
    // -1 = Back
    int run() {
        while (window.isOpen()) {
            sf::Event event;
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));

            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                    return -1;
                }

                if (event.type == sf::Event::MouseButtonPressed &&
                    event.mouseButton.button == sf::Mouse::Left) {

                    if (newGameBtn.getGlobalBounds().contains(mouse))
                        return 1;

                    if (loadGameBtn.getGlobalBounds().contains(mouse))
                        return 2;

                    if (backBtn.getGlobalBounds().contains(mouse))
                        return -1;
                }
            }

            // GUI Rendering
            window.clear(sf::Color(30, 30, 40));

            window.draw(newGameBtn);
            window.draw(newGameTxt);

            window.draw(loadGameBtn);
            window.draw(loadGameTxt);

            window.draw(backBtn);
            window.draw(backTxt);

            window.display();
        }

        return -1;
    }
};

#endif
