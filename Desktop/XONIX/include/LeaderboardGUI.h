#pragma once
#include <SFML/Graphics.hpp>
#include "leaderboard.h"   // LBEntry, Leaderboard
#include "ThemeColors.h"   // ThemeColors
#include <vector>
#include <functional>

class LeaderboardGUI {
public:
    // ctor: window ref, font ref, pointer to leaderboard, pointer to ThemeColors (owned elsewhere)
    LeaderboardGUI(sf::RenderWindow& window, sf::Font& font, Leaderboard* lb, ThemeColors* theme);

    // draw the UI once per frame
    void draw();

    // call when theme or sizes change
    void setTheme(ThemeColors* theme);

    // input handlers
    void onMouseWheelScrolled(float delta);
    void onKeyPressed(const sf::Event::KeyEvent& key);

    // optional: set how many rows per page
    void setRowsPerPage(int rows);
       bool handleClick(int mouseX, int mouseY);

private:
    sf::RenderWindow& window;
    sf::Font& font;
    Leaderboard* lb;
    ThemeColors* theme;

    // layout
    sf::Vector2f origin; // top-left of the leaderboard block
    float width;
    float height;
    int rowsPerPage;
    int scrollOffset; // 0..n

    // visual elements cached
    sf::Text titleText;
    sf::Text subtitleText;
    sf::RectangleShape background;
    sf::RectangleShape headerBar;
sf::RectangleShape backButton;
sf::Text backLabel;

    // helpers
    void rebuildStaticLayout();
    void drawRow(const LBEntry& e, int rank, int rowIndex, int visibleIndex);
    sf::Color uiColor() const;      // from theme->ui*
    sf::Color tileColor() const;    // from theme->tile*
    sf::Color textColor() const;    // adaptive (choose white/black depending on bg)
    sf::Color accentColor() const;  // player colors sample
    bool isDarkBackground() const;

};
