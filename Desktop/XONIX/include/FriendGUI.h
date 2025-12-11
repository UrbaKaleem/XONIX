#ifndef FRIENDGUI_H
#define FRIENDGUI_H

#include <SFML/Graphics.hpp>
#include "Friendsystem.h"

class FriendGUI {
private:
    sf::RenderWindow& window;
    FriendSystem* fs;
    std::string username;

    // Layout
    sf::Vector2f origin;
    float width, height;

    // UI elements
    sf::RectangleShape background;
    sf::RectangleShape headerBar;
    sf::Text titleText;

    // Back button
    sf::RectangleShape backButton;
    sf::Text backLabel;

    // Scroll
    int scrollOffset = 0;
    int rowsPerPage = 12;

    // Font
    sf::Font font;

    // Helpers
    void drawRow(const std::string& name, int rowIndex);
    void buildUI();

public:
    FriendGUI(sf::RenderWindow& win, FriendSystem* system, const std::string& user);
    void draw();
    bool handleClick(int mx, int my);
    void handleScroll(int delta);
};

#endif
