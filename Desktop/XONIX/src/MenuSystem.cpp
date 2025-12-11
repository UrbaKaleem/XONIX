#include "../include/MenuSystem.h"
#include <iostream>
#include <cmath>
using namespace std;

MenuSystem::MenuSystem(int width, int height)
    : window(sf::VideoMode(900, 750), "Xonix World")  // FIXED: Regular window instead of fullscreen
{
    window.setFramerateLimit(60);
    buttonCount = 6;
    animationClock.restart();
}

bool MenuSystem::init(const char* fontPath)
{
    if (!font.loadFromFile(fontPath)) {
        std::cout << "Error loading font.\n";
        return false;
    }
    createButtons();
    return true;
}

void MenuSystem::createButtons()
{
    const char* labels[MAX_BUTTONS] = {
        "PLAY GAME",              // Changed from "PLAY SINGLE PLAYER"
        "LEADERBOARD",
        "PLAY MULTIPLAYER",
        "FRIENDS",
        "INVENTORY",
        "EXIT"
    };
    
    float w = 380;
    float h = 70;
    float x = 260;
    float y = 220;
    float spacing = 88;
    
    for (int i = 0; i < buttonCount; i++)
    {
        buttons[i].active = true;
        
        // Gradient-style buttons with modern look
        buttons[i].rect.setSize(sf::Vector2f(w, h));
        buttons[i].rect.setPosition(x, y + i * spacing);
        
        // Different color per button for Pinterest aesthetic
        sf::Color buttonColors[6] = {
            sf::Color(255, 107, 107, 230),  // Coral Red
            sf::Color(255, 159, 64, 230),   // Orange
            sf::Color(72, 219, 251, 230),   // Cyan
            sf::Color(106, 176, 76, 230),   // Green
            sf::Color(186, 104, 200, 230),  // Purple
            sf::Color(255, 71, 87, 230)     // Red
        };
        
        buttons[i].rect.setFillColor(buttonColors[i]);
        buttons[i].rect.setOutlineThickness(0);
        
        // Button text - bold and centered
        buttons[i].text.setFont(font);
        buttons[i].text.setString(labels[i]);
        buttons[i].text.setCharacterSize(26);
        buttons[i].text.setFillColor(sf::Color::White);
        buttons[i].text.setStyle(sf::Text::Bold);
        buttons[i].text.setLetterSpacing(1.2f);
        
        // Center text in button
        sf::FloatRect textBounds = buttons[i].text.getLocalBounds();
        buttons[i].text.setOrigin(textBounds.left + textBounds.width / 2.0f,
                                   textBounds.top + textBounds.height / 2.0f);
        buttons[i].text.setPosition(x + w / 2.0f, y + i * spacing + h / 2.0f);
    }
}

int MenuSystem::getButtonAt(float mx, float my)
{
    for (int i = 0; i < buttonCount; i++)
    {
        if (buttons[i].rect.getGlobalBounds().contains(mx, my))
            return i;
    }
    return -1;
}

int MenuSystem::showMainMenu(const std::string& username)
{
    // Large bold title with modern styling
    sf::Text title("XONIX", font, 96);
    title.setFillColor(sf::Color(255, 255, 255));
    title.setStyle(sf::Text::Bold);
    title.setLetterSpacing(2.0f);
    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin(titleBounds.left + titleBounds.width / 2.0f,
                    titleBounds.top + titleBounds.height / 2.0f);
    title.setPosition(450, 70);
    
    // Stylized subtitle
    sf::Text subtitle("W O R L D", font, 28);
    subtitle.setFillColor(sf::Color(255, 255, 255, 200));
    subtitle.setLetterSpacing(3.0f);
    sf::FloatRect subBounds = subtitle.getLocalBounds();
    subtitle.setOrigin(subBounds.left + subBounds.width / 2.0f,
                       subBounds.top + subBounds.height / 2.0f);
    subtitle.setPosition(450, 135);
    
    // Trendy accent line under title
    sf::RectangleShape accentLine(sf::Vector2f(200, 4));
    accentLine.setPosition(350, 155);
    accentLine.setFillColor(sf::Color(255, 107, 107));
    
    // Modern user card
    sf::RectangleShape userCard(sf::Vector2f(280, 70));
    userCard.setPosition(25, 20);
    userCard.setFillColor(sf::Color(255, 255, 255, 240));
    
    // Drop shadow for user card
    sf::RectangleShape userCardShadow(sf::Vector2f(280, 70));
    userCardShadow.setPosition(30, 25);
    userCardShadow.setFillColor(sf::Color(0, 0, 0, 30));
    
    sf::Text userLabel("PLAYER", font, 14);
    userLabel.setPosition(40, 30);
    userLabel.setFillColor(sf::Color(150, 150, 150));
    userLabel.setLetterSpacing(2.0f);
    userLabel.setStyle(sf::Text::Bold);
    
    sf::Text userName(username, font, 24);
    userName.setPosition(40, 50);
    userName.setFillColor(sf::Color(50, 50, 50));
    userName.setStyle(sf::Text::Bold);
    
    // Decorative circles (Pinterest style)
    sf::CircleShape deco1(120);
    deco1.setPosition(-60, 450);
    deco1.setFillColor(sf::Color(255, 107, 107, 40));
    
    sf::CircleShape deco2(90);
    deco2.setPosition(750, 100);
    deco2.setFillColor(sf::Color(72, 219, 251, 40));
    
    sf::CircleShape deco3(140);
    deco3.setPosition(700, 480);
    deco3.setFillColor(sf::Color(186, 104, 200, 40));
    
    int hoveredButton = -1;
    
    // Button colors for hover effect
    sf::Color buttonColors[6] = {
        sf::Color(255, 107, 107, 230),
        sf::Color(255, 159, 64, 230),
        sf::Color(72, 219, 251, 230),
        sf::Color(106, 176, 76, 230),
        sf::Color(186, 104, 200, 230),
        sf::Color(255, 71, 87, 230)
    };
    
    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                return 6;
                
            // ADDED: Allow ESC key to exit menu
            if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Escape)
                return 6;
                
            if (e.type == sf::Event::MouseMoved)
            {
                hoveredButton = getButtonAt(e.mouseMove.x, e.mouseMove.y);
                
                for (int i = 0; i < buttonCount; i++)
                {
                    if (i == hoveredButton)
                    {
                        // Brighten on hover
                        sf::Color hoverColor = buttonColors[i];
                        hoverColor.r = (hoverColor.r > 235) ? 255 : hoverColor.r + 20;
                        hoverColor.g = (hoverColor.g > 235) ? 255 : hoverColor.g + 20;
                        hoverColor.b = (hoverColor.b > 235) ? 255 : hoverColor.b + 20;
                        buttons[i].rect.setFillColor(hoverColor);
                        
                        // Scale effect
                        buttons[i].rect.setSize(sf::Vector2f(390, 72));
                        sf::Vector2f originalPos = sf::Vector2f(260, 220 + i * 88);
                        buttons[i].rect.setPosition(originalPos.x - 5, originalPos.y - 1);
                        
                        // Adjust text position
                        sf::FloatRect textBounds = buttons[i].text.getLocalBounds();
                        buttons[i].text.setOrigin(textBounds.left + textBounds.width / 2.0f,
                                                   textBounds.top + textBounds.height / 2.0f);
                        buttons[i].text.setPosition(originalPos.x + 190, originalPos.y + 35);
                    }
                    else
                    {
                        buttons[i].rect.setFillColor(buttonColors[i]);
                        buttons[i].rect.setSize(sf::Vector2f(380, 70));
                        sf::Vector2f originalPos = sf::Vector2f(260, 220 + i * 88);
                        buttons[i].rect.setPosition(originalPos.x, originalPos.y);
                        
                        // Reset text position
                        sf::FloatRect textBounds = buttons[i].text.getLocalBounds();
                        buttons[i].text.setOrigin(textBounds.left + textBounds.width / 2.0f,
                                                   textBounds.top + textBounds.height / 2.0f);
                        buttons[i].text.setPosition(originalPos.x + 190, originalPos.y + 35);
                    }
                }
            }
            
            if (e.type == sf::Event::MouseButtonPressed &&
                e.mouseButton.button == sf::Mouse::Left)
            {
                int clicked = getButtonAt(e.mouseButton.x, e.mouseButton.y);
                if (clicked >= 0)
                    return clicked + 1;
            }
        }
        
        // Soft animated background
        float time = animationClock.getElapsedTime().asSeconds();
        int bg1 = 245 + static_cast<int>(10 * sin(time * 0.3f));
        int bg2 = 240 + static_cast<int>(10 * cos(time * 0.2f));
        int bg3 = 250 + static_cast<int>(5 * sin(time * 0.4f));
        
        window.clear(sf::Color(bg1, bg2, bg3));
        
        // Draw decorative circles
        window.draw(deco1);
        window.draw(deco2);
        window.draw(deco3);
        
        // Draw user card with shadow
        window.draw(userCardShadow);
        window.draw(userCard);
        window.draw(userLabel);
        window.draw(userName);
        
        // Draw title elements
        window.draw(title);
        window.draw(subtitle);
        window.draw(accentLine);
        
        // Draw buttons with soft shadows
        for (int i = 0; i < buttonCount; i++)
        {
            // Soft shadow
            sf::RectangleShape shadow = buttons[i].rect;
            shadow.setPosition(buttons[i].rect.getPosition().x + 6,
                              buttons[i].rect.getPosition().y + 6);
            shadow.setFillColor(sf::Color(0, 0, 0, 40));
            window.draw(shadow);
            
            // Button
            window.draw(buttons[i].rect);
            window.draw(buttons[i].text);
        }
        
        window.display();
    }
    return 6;
}

int MenuSystem::showModeMenu() {
    cout << "Select Mode:\n";
    cout << "1. Single Player\n";
    cout << "2. Multiplayer\n";
    int choice;
    cin >> choice;
    return choice;
}

bool MenuSystem::askMultiplayer() {
    int choice = 0;
    cout << "Play Multiplayer? (1 = Yes, 0 = No): ";
    cin >> choice;
    return (choice == 1);
}