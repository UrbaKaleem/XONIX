#include "InventoryMenu.h"
#include <algorithm>

InventoryMenu::InventoryMenu(sf::RenderWindow& win, sf::Font& f, const ThemeColors& themeColors)
    : window(win), font(f), colors(themeColors)
{
    // Title
    title.setFont(font);
    title.setString("Inventory & Themes");
    title.setCharacterSize(50);
    title.setFillColor(sf::Color(colors.uiR, colors.uiG, colors.uiB));
    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin(titleBounds.left + titleBounds.width / 2.0f,
                    titleBounds.top + titleBounds.height / 2.0f);
    title.setPosition(window.getSize().x / 2.0f, 70);

    // Button setup lambda
    auto setupButton = [&](sf::Text& text, const std::string& str, float yPos) {
        text.setFont(font);
        text.setString(str);
        text.setCharacterSize(36);
        text.setFillColor(sf::Color::White);

        sf::FloatRect bounds = text.getLocalBounds();
        bounds.width += 40;  // horizontal padding
        bounds.height += 20; // vertical padding

        sf::RectangleShape* button = new sf::RectangleShape(sf::Vector2f(bounds.width, bounds.height));
        button->setFillColor(sf::Color(colors.uiR, colors.uiG, colors.uiB));
        button->setOutlineThickness(3);
        button->setOutlineColor(sf::Color(200, 200, 200));
        button->setPosition(window.getSize().x / 2.0f - bounds.width / 2.0f, yPos);

        text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
        text.setPosition(window.getSize().x / 2.0f, yPos + bounds.height / 2.0f);

        return button;
    };

    // Single rectangle per button
    btnPowerupsRect = setupButton(btnPowerups, "View Power-Ups", 250);
    btnThemesRect    = setupButton(btnThemes, "Change Theme", 350);
    btnBackRect      = setupButton(btnBack, "Back", 450);
}

void InventoryMenu::setTheme(const ThemeColors& themeColors) {
    colors = themeColors;

    // Update title and buttons to match new theme
    title.setFillColor(sf::Color(colors.uiR, colors.uiG, colors.uiB));
    btnPowerupsRect->setFillColor(sf::Color(colors.uiR, colors.uiG, colors.uiB));
    btnThemesRect->setFillColor(sf::Color(colors.uiR, colors.uiG, colors.uiB));
    btnBackRect->setFillColor(sf::Color(colors.uiR, colors.uiG, colors.uiB));
}

int InventoryMenu::handleClick(int x, int y) {
    if (btnPowerupsRect->getGlobalBounds().contains(x, y)) return 1;
    if (btnThemesRect->getGlobalBounds().contains(x, y)) return 2;
    if (btnBackRect->getGlobalBounds().contains(x, y)) return -1;
    return 0;
}

void InventoryMenu::updateButtonColors(sf::Vector2f mousePos) {
    auto update = [&](sf::RectangleShape* bg){
        if(bg->getGlobalBounds().contains(mousePos)){
            bg->setFillColor(sf::Color(std::min(colors.uiR+40,255),
                                       std::min(colors.uiG+40,255),
                                       std::min(colors.uiB+40,255)));
        } else {
            bg->setFillColor(sf::Color(colors.uiR, colors.uiG, colors.uiB));
        }
    };

    update(btnPowerupsRect);
    update(btnThemesRect);
    update(btnBackRect);
}

int InventoryMenu::run() {
    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                int res = handleClick(event.mouseButton.x, event.mouseButton.y);
                if (res != 0) return res;
            }
        }

        updateButtonColors(mousePos);

        window.clear(sf::Color(colors.bgR, colors.bgG, colors.bgB));

        // Draw everything
        window.draw(title);
        window.draw(*btnPowerupsRect);
        window.draw(btnPowerups);
        window.draw(*btnThemesRect);
        window.draw(btnThemes);
        window.draw(*btnBackRect);
        window.draw(btnBack);

        window.display(); // only call display once per frame
    }

    return -1;
}
