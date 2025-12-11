#ifndef INVENTORY_MENU_H
#define INVENTORY_MENU_H

#include <SFML/Graphics.hpp>
#include <string>
#include "ThemeColors.h"

class InventoryMenu {
public:
    InventoryMenu(sf::RenderWindow& win, sf::Font& f, const ThemeColors& themeColors);
    void setTheme(const ThemeColors& themeColors); // Update colors dynamically
    int run(); // returns 1 = View powerups, 2 = Themes, -1 = Back

private:
    sf::RenderWindow& window;
    sf::Font& font;
    ThemeColors colors;

    sf::Text title;
    sf::Text btnPowerups;
    sf::Text btnThemes;
    sf::Text btnBack;

    sf::RectangleShape btnPowerupsBg;
    sf::RectangleShape btnThemesBg;
    sf::RectangleShape btnBackBg;
    sf::RectangleShape* btnPowerupsRect;
sf::RectangleShape* btnThemesRect;
sf::RectangleShape* btnBackRect;

    int handleClick(int x, int y);
    void updateButtonColors(sf::Vector2f mousePos);
};

#endif
