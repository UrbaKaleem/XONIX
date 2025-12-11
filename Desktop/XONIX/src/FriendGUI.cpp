#include "FriendGUI.h"
#include <iostream>

FriendGUI::FriendGUI(sf::RenderWindow& win, FriendSystem* system, const std::string& user)
    : window(win), fs(system), username(user)
{
    font.loadFromFile("data/font.ttf");

    origin = { 100, 80 };
    width = 600;
    height = 500;

    buildUI();
}

void FriendGUI::buildUI()
{
    background.setPosition(origin);
    background.setSize({ width, height });
    background.setFillColor({ 40, 40, 40 });

    headerBar.setSize({ width, 72 });
    headerBar.setPosition(origin);
    headerBar.setFillColor({ 60, 60, 60 });

    titleText.setFont(font);
    titleText.setString("Friends List");
    titleText.setCharacterSize(30);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(origin.x + 20, origin.y + 15);

    backButton.setPosition(origin.x + width - 110, origin.y + 12);
    backButton.setSize({ 90, 32 });
    backButton.setFillColor(sf::Color(80, 80, 80));

    backLabel.setFont(font);
    backLabel.setString("Back");
    backLabel.setCharacterSize(18);
    backLabel.setFillColor(sf::Color::White);

    backLabel.setPosition(
        backButton.getPosition().x + 22,
        backButton.getPosition().y + 5
    );
}
void FriendGUI::drawRow(const std::string& name, int rowIndex)
{
    float rowH = (height - 80) / rowsPerPage;
    float y = origin.y + 80 + rowIndex * rowH;

    sf::RectangleShape row({ width - 24, rowH - 4 });
    row.setPosition(origin.x + 12, y);
    row.setFillColor(rowIndex % 2 == 0 ? sf::Color(50,50,50) : sf::Color(60,60,60));

    window.draw(row);

    sf::Text t;
    t.setFont(font);
    t.setCharacterSize(20);
    t.setString(name);
    t.setFillColor(sf::Color::White);
    t.setPosition(origin.x + 26, y + 8);

    window.draw(t);
}
void FriendGUI::draw()
{
    FriendNode* head = nullptr;
    fs->loadFriends(username, head);

    window.draw(background);
    window.draw(headerBar);
    window.draw(titleText);

    std::vector<std::string> names;

    for (FriendNode* n = head; n; n = n->next)
        names.push_back(n->name);

    int total = names.size();
    int visible = std::min(rowsPerPage, total - scrollOffset);

    for (int i = 0; i < visible; i++)
        drawRow(names[scrollOffset + i], i);

    window.draw(backButton);
    window.draw(backLabel);
}
bool FriendGUI::handleClick(int mx, int my)
{
    if (backButton.getGlobalBounds().contains(mx, my))
        return true;  // tell main.cpp to close this GUI

    return false;
}
void FriendGUI::handleScroll(int delta)
{
    scrollOffset -= delta;
    if (scrollOffset < 0) scrollOffset = 0;
}
