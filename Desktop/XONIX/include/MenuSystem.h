#ifndef MENUSYSTEM_H
#define MENUSYSTEM_H
#include <SFML/Graphics.hpp>
#include <string>

class MenuSystem {
private:
    sf::RenderWindow window;
    sf::Font font;
    sf::Clock animationClock;
    
    static const int MAX_BUTTONS = 6;
    
    struct Button {
        sf::RectangleShape rect;
        sf::Text text;
        bool active;
    };
    
    Button buttons[MAX_BUTTONS];
    int buttonCount;

public:
    MenuSystem(int width = 900, int height = 650);
    bool init(const char* fontPath);
    int showMainMenu(const std::string& username);
    int showModeMenu();
    bool askMultiplayer();

private:
    int getButtonAt(float mx, float my);
    void createButtons();
};

#endif