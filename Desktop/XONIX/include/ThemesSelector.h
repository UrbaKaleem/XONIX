#ifndef THEME_SELECTOR_H
#define THEME_SELECTOR_H

#include <SFML/Graphics.hpp>
#include "Themes.h"
#include "ThemeNode.h"
#include "Player.h"
#include <iostream>

class ThemeSelector {
private:
    sf::RenderWindow& window;
    sf::Font& font;
    Themes* themeTree;
    Player* player;
    
    // Store themes in array (max 20 themes)
    struct ThemeDisplay {
        int id;
        string name;
        string desc;
        ThemeColors colors;
        bool active;
        
        ThemeDisplay() : id(-1), name(""), desc(""), active(false) {}
    };
    
    ThemeDisplay themes[20];
    int themeCount;
    int selectedIndex;
    int currentPlayerTheme;
    
    // UI Elements
    sf::RectangleShape themeCards[20];
    sf::Text themeNames[20];
    sf::Text themeDescs[20];
    sf::RectangleShape colorPreviews[20];
    
    sf::RectangleShape applyButton;
    sf::Text applyButtonText;
    
    sf::RectangleShape backButton;
    sf::Text backButtonText;
    
    sf::Text titleText;
    sf::Text currentThemeText;
    
    sf::Clock animClock;
    
public:
    ThemeSelector(sf::RenderWindow& win, sf::Font& f, Themes* tt, Player* p)
        : window(win), font(f), themeTree(tt), player(p), 
          themeCount(0), selectedIndex(-1), currentPlayerTheme(0) {
        loadThemesFromTree();
        setupUI();
    }
    
    void loadThemesFromTree() {
        themeCount = 0;
        
        // Callback function to collect themes
        auto collectTheme = [](ThemeNode* node) {
            // This will be called by the tree traversal
        };
        
        // Manual traversal to collect themes into array
        collectThemesRecursive(themeTree->getRoot());
        
        currentPlayerTheme = player->getThemeID();
        selectedIndex = currentPlayerTheme;
    }
    
    void collectThemesRecursive(ThemeNode* node) {
        if (!node || themeCount >= 20) return;
        
        collectThemesRecursive(node->left);
        
        themes[themeCount].id = node->id;
        themes[themeCount].name = node->name;
        themes[themeCount].desc = node->desc;
        themes[themeCount].colors = node->colors;
        themes[themeCount].active = true;
        themeCount++;
        
        collectThemesRecursive(node->right);
    }
    
    void setupUI() {
        // Title
        titleText.setFont(font);
        titleText.setString("THEME SELECTION");
        titleText.setCharacterSize(48);
        titleText.setFillColor(sf::Color::White);
        titleText.setStyle(sf::Text::Bold);
        sf::FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setOrigin(titleBounds.left + titleBounds.width / 2.0f,
                           titleBounds.top + titleBounds.height / 2.0f);
        titleText.setPosition(450, 50);
        
        // Current theme indicator
        currentThemeText.setFont(font);
        currentThemeText.setString("Current: " + themes[currentPlayerTheme].name);
        currentThemeText.setCharacterSize(20);
        currentThemeText.setFillColor(sf::Color(200, 200, 200));
        sf::FloatRect ctBounds = currentThemeText.getLocalBounds();
        currentThemeText.setOrigin(ctBounds.left + ctBounds.width / 2.0f,
                                   ctBounds.top + ctBounds.height / 2.0f);
        currentThemeText.setPosition(450, 95);
        
        // Theme cards (2 columns, 4 rows visible at a time)
        float startX = 100;
        float startY = 150;
        float cardWidth = 350;
        float cardHeight = 100;
        float spacingX = 400;
        float spacingY = 120;
        
        for (int i = 0; i < themeCount && i < 8; i++) {
            int row = i / 2;
            int col = i % 2;
            
            float x = startX + col * spacingX;
            float y = startY + row * spacingY;
            
            // Card background
            themeCards[i].setSize(sf::Vector2f(cardWidth, cardHeight));
            themeCards[i].setPosition(x, y);
            themeCards[i].setFillColor(sf::Color(50, 50, 70, 200));
            themeCards[i].setOutlineThickness(3);
            themeCards[i].setOutlineColor(sf::Color(100, 100, 130));
            
            // Theme name
            themeNames[i].setFont(font);
            themeNames[i].setString(themes[i].name);
            themeNames[i].setCharacterSize(24);
            themeNames[i].setFillColor(sf::Color::White);
            themeNames[i].setStyle(sf::Text::Bold);
            themeNames[i].setPosition(x + 15, y + 10);
            
            // Theme description
            themeDescs[i].setFont(font);
            themeDescs[i].setString(themes[i].desc);
            themeDescs[i].setCharacterSize(14);
            themeDescs[i].setFillColor(sf::Color(200, 200, 200));
            themeDescs[i].setPosition(x + 15, y + 40);
            
            // Color preview (small colored box)
            colorPreviews[i].setSize(sf::Vector2f(80, 40));
            colorPreviews[i].setPosition(x + cardWidth - 95, y + 50);
            colorPreviews[i].setFillColor(sf::Color(
                themes[i].colors.tileR,
                themes[i].colors.tileG,
                themes[i].colors.tileB
            ));
            colorPreviews[i].setOutlineThickness(2);
            colorPreviews[i].setOutlineColor(sf::Color::White);
        }
        
        // Apply button
        applyButton.setSize(sf::Vector2f(200, 50));
        applyButton.setPosition(250, 650);
        applyButton.setFillColor(sf::Color(50, 200, 50));
        applyButton.setOutlineThickness(3);
        applyButton.setOutlineColor(sf::Color(30, 150, 30));
        
        applyButtonText.setFont(font);
        applyButtonText.setString("APPLY THEME");
        applyButtonText.setCharacterSize(20);
        applyButtonText.setFillColor(sf::Color::White);
        applyButtonText.setStyle(sf::Text::Bold);
        sf::FloatRect abBounds = applyButtonText.getLocalBounds();
        applyButtonText.setOrigin(abBounds.left + abBounds.width / 2.0f,
                                   abBounds.top + abBounds.height / 2.0f);
        applyButtonText.setPosition(350, 675);
        
        // Back button
        backButton.setSize(sf::Vector2f(200, 50));
        backButton.setPosition(500, 650);
        backButton.setFillColor(sf::Color(200, 50, 50));
        backButton.setOutlineThickness(3);
        backButton.setOutlineColor(sf::Color(150, 30, 30));
        
        backButtonText.setFont(font);
        backButtonText.setString("BACK");
        backButtonText.setCharacterSize(20);
        backButtonText.setFillColor(sf::Color::White);
        backButtonText.setStyle(sf::Text::Bold);
        sf::FloatRect bbBounds = backButtonText.getLocalBounds();
        backButtonText.setOrigin(bbBounds.left + bbBounds.width / 2.0f,
                                 bbBounds.top + bbBounds.height / 2.0f);
        backButtonText.setPosition(600, 675);
    }
    
    int run() {
        bool running = true;
        bool themeChanged = false;
        
        while (running && window.isOpen()) {
            sf::Event event;
            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                    return -1;
                }
                
                if (event.type == sf::Event::MouseButtonPressed && 
                    event.mouseButton.button == sf::Mouse::Left) {
                    
                    // Check theme card clicks
                    for (int i = 0; i < themeCount && i < 8; i++) {
                        if (themeCards[i].getGlobalBounds().contains(mousePos)) {
                            selectedIndex = i;
                            break;
                        }
                    }
                    
                    // Check apply button
                    if (applyButton.getGlobalBounds().contains(mousePos) && selectedIndex >= 0) {
                        player->setThemeID(themes[selectedIndex].id);
                        player->saveToFile();
                        currentPlayerTheme = themes[selectedIndex].id;
                        currentThemeText.setString("Current: " + themes[selectedIndex].name);
                        sf::FloatRect ctBounds = currentThemeText.getLocalBounds();
                        currentThemeText.setOrigin(ctBounds.left + ctBounds.width / 2.0f,
                                                   ctBounds.top + ctBounds.height / 2.0f);
                        currentThemeText.setPosition(450, 95);
                        themeChanged = true;
                        std::cout << "Theme applied: " << themes[selectedIndex].name << std::endl;
                    }
                    
                    // Check back button
                    if (backButton.getGlobalBounds().contains(mousePos)) {
                        running = false;
                    }
                }
            }
            
            // Update hover effects
            for (int i = 0; i < themeCount && i < 8; i++) {
                if (themeCards[i].getGlobalBounds().contains(mousePos)) {
                    themeCards[i].setFillColor(sf::Color(70, 70, 100, 220));
                } else if (i == selectedIndex) {
                    themeCards[i].setFillColor(sf::Color(80, 120, 180, 220));
                    themeCards[i].setOutlineColor(sf::Color(120, 180, 255));
                } else {
                    themeCards[i].setFillColor(sf::Color(50, 50, 70, 200));
                    themeCards[i].setOutlineColor(sf::Color(100, 100, 130));
                }
            }
            
            if (applyButton.getGlobalBounds().contains(mousePos)) {
                applyButton.setFillColor(sf::Color(70, 230, 70));
            } else {
                applyButton.setFillColor(sf::Color(50, 200, 50));
            }
            
            if (backButton.getGlobalBounds().contains(mousePos)) {
                backButton.setFillColor(sf::Color(230, 70, 70));
            } else {
                backButton.setFillColor(sf::Color(200, 50, 50));
            }
            
            // Render
            window.clear(sf::Color(30, 30, 50));
            
            // Draw title
            window.draw(titleText);
            window.draw(currentThemeText);
            
            // Draw theme cards
            for (int i = 0; i < themeCount && i < 8; i++) {
                window.draw(themeCards[i]);
                window.draw(themeNames[i]);
                window.draw(themeDescs[i]);
                window.draw(colorPreviews[i]);
            }
            
            // Draw buttons
            window.draw(applyButton);
            window.draw(applyButtonText);
            window.draw(backButton);
            window.draw(backButtonText);
            
            window.display();
        }
        
        return themeChanged ? 1 : 0;
    }
};

#endif // THEME_SELECTOR_H