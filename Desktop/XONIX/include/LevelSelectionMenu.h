#ifndef LEVEL_SELECTION_MENU_H
#define LEVEL_SELECTION_MENU_H

#include <SFML/Graphics.hpp>
#include "GameEngine.h"
#include <iostream>
#include <cmath>

class LevelSelectionMenu {
private:
    sf::RenderWindow& window;
    sf::Font& font;
    
    // Difficulty cards
    struct DifficultyCard {
        sf::RectangleShape shape;
        sf::Text title;
        sf::Text description;
        sf::Text stats;
        int difficulty;  // CHANGED: int instead of GameDifficulty
        bool hovered;
        
        DifficultyCard() : difficulty(DIFFICULTY_MEDIUM), hovered(false) {}  // CHANGED: Use #define constant
    };
    
    DifficultyCard cards[3];
    int selectedDifficulty;
    
    sf::RectangleShape startButton;
    sf::Text startButtonText;
    
    sf::RectangleShape backButton;
    sf::Text backButtonText;
    
    sf::Text titleText;
    sf::Clock animClock;

public:
    LevelSelectionMenu(sf::RenderWindow& win, sf::Font& f) 
        : window(win), font(f), selectedDifficulty(-1) {
        setupUI();
    }
    
    void setupUI() {
        // Title
        titleText.setFont(font);
        titleText.setString("SELECT DIFFICULTY");
        titleText.setCharacterSize(48);
        titleText.setFillColor(sf::Color::White);
        titleText.setStyle(sf::Text::Bold);
        titleText.setLetterSpacing(2.0f);
        
        sf::FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setOrigin(titleBounds.left + titleBounds.width / 2.0f,
                           titleBounds.top + titleBounds.height / 2.0f);
        titleText.setPosition(450, 60);
        
        // Setup difficulty cards
        const char* titles[3] = {"EASY", "MEDIUM", "HARD"};
        const char* descs[3] = {
            "Perfect for beginners\nRelaxed gameplay",
            "Balanced challenge\nRecommended for most",
            "Intense difficulty\nFor experienced players"
        };
        const char* stats[3] = {
            "• 2 Enemies\n• Slower speed (70%)\n• More power-ups (15s)",
            "• 4 Enemies\n• Normal speed (100%)\n• Standard power-ups (20s)",
            "• 6 Enemies\n• Fast speed (150%)\n• Fewer power-ups (25s)"
        };
        
        sf::Color colors[3] = {
            sf::Color(100, 200, 100, 230),  // Green for Easy
            sf::Color(255, 180, 50, 230),   // Orange for Medium
            sf::Color(255, 80, 80, 230)     // Red for Hard
        };
        
        float cardWidth = 250;
        float cardHeight = 320;
        float startX = 75;
        float startY = 160;
        float spacing = 275;
        
        for (int i = 0; i < 3; i++) {
            cards[i].difficulty = i;  // CHANGED: Just assign 0, 1, 2 directly (no cast)
            cards[i].hovered = false;
            
            // Card shape
            cards[i].shape.setSize(sf::Vector2f(cardWidth, cardHeight));
            cards[i].shape.setPosition(startX + i * spacing, startY);
            cards[i].shape.setFillColor(colors[i]);
            cards[i].shape.setOutlineThickness(4);
            cards[i].shape.setOutlineColor(sf::Color(colors[i].r - 40, colors[i].g - 40, colors[i].b - 40));
            
            // Title
            cards[i].title.setFont(font);
            cards[i].title.setString(titles[i]);
            cards[i].title.setCharacterSize(36);
            cards[i].title.setFillColor(sf::Color::White);
            cards[i].title.setStyle(sf::Text::Bold);
            
            sf::FloatRect tBounds = cards[i].title.getLocalBounds();
            cards[i].title.setOrigin(tBounds.left + tBounds.width / 2.0f,
                                     tBounds.top + tBounds.height / 2.0f);
            cards[i].title.setPosition(startX + i * spacing + cardWidth / 2, startY + 40);
            
            // Description
            cards[i].description.setFont(font);
            cards[i].description.setString(descs[i]);
            cards[i].description.setCharacterSize(16);
            cards[i].description.setFillColor(sf::Color(255, 255, 255, 230));
            cards[i].description.setPosition(startX + i * spacing + 20, startY + 80);
            
            // Stats
            cards[i].stats.setFont(font);
            cards[i].stats.setString(stats[i]);
            cards[i].stats.setCharacterSize(15);
            cards[i].stats.setFillColor(sf::Color::White);
            cards[i].stats.setStyle(sf::Text::Bold);
            cards[i].stats.setPosition(startX + i * spacing + 20, startY + 160);
        }
        
        // Start button
        startButton.setSize(sf::Vector2f(250, 60));
        startButton.setPosition(325, 560);
        startButton.setFillColor(sf::Color(70, 130, 180, 200));
        startButton.setOutlineThickness(3);
        startButton.setOutlineColor(sf::Color(50, 100, 150));
        
        startButtonText.setFont(font);
        startButtonText.setString("START GAME");
        startButtonText.setCharacterSize(26);
        startButtonText.setFillColor(sf::Color::White);
        startButtonText.setStyle(sf::Text::Bold);
        
        sf::FloatRect sbBounds = startButtonText.getLocalBounds();
        startButtonText.setOrigin(sbBounds.left + sbBounds.width / 2.0f,
                                   sbBounds.top + sbBounds.height / 2.0f);
        startButtonText.setPosition(450, 590);
        
        // Back button
        backButton.setSize(sf::Vector2f(150, 50));
        backButton.setPosition(375, 640);
        backButton.setFillColor(sf::Color(150, 50, 50, 200));
        backButton.setOutlineThickness(3);
        backButton.setOutlineColor(sf::Color(120, 30, 30));
        
        backButtonText.setFont(font);
        backButtonText.setString("BACK");
        backButtonText.setCharacterSize(20);
        backButtonText.setFillColor(sf::Color::White);
        backButtonText.setStyle(sf::Text::Bold);
        
        sf::FloatRect bbBounds = backButtonText.getLocalBounds();
        backButtonText.setOrigin(bbBounds.left + bbBounds.width / 2.0f,
                                 bbBounds.top + bbBounds.height / 2.0f);
        backButtonText.setPosition(450, 665);
    }
    
    // Returns selected difficulty (0=Easy, 1=Medium, 2=Hard, -1=cancelled)
    int run() {
        selectedDifficulty = -1;
        bool running = true;
        
        while (running && window.isOpen()) {
            sf::Event event;
            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                    return -1;
                }
                
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                    return -1;
                }
                
                if (event.type == sf::Event::MouseButtonPressed && 
                    event.mouseButton.button == sf::Mouse::Left) {
                    
                    // Check card clicks
                    for (int i = 0; i < 3; i++) {
                        if (cards[i].shape.getGlobalBounds().contains(mousePos)) {
                            selectedDifficulty = i;  // Returns 0, 1, or 2
                            break;
                        }
                    }
                    
                    // Check start button
                    if (startButton.getGlobalBounds().contains(mousePos)) {
                        if (selectedDifficulty >= 0) {
                            running = false;
                        } else {
                            std::cout << "Please select a difficulty first!\n";
                        }
                    }
                    
                    // Check back button
                    if (backButton.getGlobalBounds().contains(mousePos)) {
                        return -1;
                    }
                }
            }
            
            // Update hover effects
            for (int i = 0; i < 3; i++) {
                cards[i].hovered = cards[i].shape.getGlobalBounds().contains(mousePos);
                
                if (i == selectedDifficulty) {
                    // Selected card - bright and scaled
                    cards[i].shape.setOutlineThickness(6);
                    sf::Vector2f scale(1.05f, 1.05f);
                    cards[i].shape.setScale(scale);
                    cards[i].title.setScale(scale);
                    cards[i].description.setScale(scale);
                    cards[i].stats.setScale(scale);
                } else if (cards[i].hovered) {
                    // Hovered card - slightly scaled
                    cards[i].shape.setOutlineThickness(5);
                    sf::Vector2f scale(1.02f, 1.02f);
                    cards[i].shape.setScale(scale);
                    cards[i].title.setScale(scale);
                    cards[i].description.setScale(scale);
                    cards[i].stats.setScale(scale);
                } else {
                    // Normal card
                    cards[i].shape.setOutlineThickness(4);
                    sf::Vector2f scale(1.0f, 1.0f);
                    cards[i].shape.setScale(scale);
                    cards[i].title.setScale(scale);
                    cards[i].description.setScale(scale);
                    cards[i].stats.setScale(scale);
                }
            }
            
            // Button hover effects
            if (startButton.getGlobalBounds().contains(mousePos)) {
                startButton.setFillColor(sf::Color(90, 160, 220, 230));
            } else {
                startButton.setFillColor(sf::Color(70, 130, 180, 200));
            }
            
            if (backButton.getGlobalBounds().contains(mousePos)) {
                backButton.setFillColor(sf::Color(180, 70, 70, 230));
            } else {
                backButton.setFillColor(sf::Color(150, 50, 50, 200));
            }
            
            // Render
            float time = animClock.getElapsedTime().asSeconds();
            int bg1 = 30 + static_cast<int>(10 * sin(time * 0.3f));
            int bg2 = 30 + static_cast<int>(10 * cos(time * 0.2f));
            int bg3 = 50 + static_cast<int>(5 * sin(time * 0.4f));
            
            window.clear(sf::Color(bg1, bg2, bg3));
            
            // Draw title
            window.draw(titleText);
            
            // Draw cards
            for (int i = 0; i < 3; i++) {
                // Draw shadow
                sf::RectangleShape shadow = cards[i].shape;
                shadow.setPosition(cards[i].shape.getPosition().x + 8,
                                  cards[i].shape.getPosition().y + 8);
                shadow.setFillColor(sf::Color(0, 0, 0, 60));
                shadow.setOutlineThickness(0);
                window.draw(shadow);
                
                // Draw card
                window.draw(cards[i].shape);
                window.draw(cards[i].title);
                window.draw(cards[i].description);
                window.draw(cards[i].stats);
            }
            
            // Draw buttons
            window.draw(startButton);
            window.draw(startButtonText);
            window.draw(backButton);
            window.draw(backButtonText);
            
            window.display();
        }
        
        return selectedDifficulty;  // Returns 0, 1, or 2
    }
};

#endif // LEVEL_SELECTION_MENU_H