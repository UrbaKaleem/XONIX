
#include "FriendSystemGUI.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <algorithm>

FriendSystemGUI::FriendSystemGUI(sf::RenderWindow& win, sf::Font& f, FriendSystem* fs, Player* p, Themes* t)
    : window(win), font(f), friendSystem(fs), player(p), themes(t),
      currentState(MAIN_MENU), scrollOffset(0), maxScroll(0), 
      isTyping(false), messageTimer(0), hasCheckedLoginRequests(false), 
      unreadRequestCount(0) {
    
    setTheme(player->getThemeID());
    initializeButtons();
    loadFriendsList();
    
    // Check for pending requests on startup
    onUserLogin();
}


void FriendSystemGUI::setTheme(int themeID) {
    switch(themeID) {
        case 0: // Default - Soft Blue
            bgColor = sf::Color(230, 240, 250);
            panelColor = sf::Color(255, 255, 255);
            accentColor = sf::Color(135, 206, 250);
            textColor = sf::Color(40, 50, 70);
            secondaryTextColor = sf::Color(100, 120, 140);
            buttonColor = sf::Color(173, 216, 230);
            buttonHoverColor = sf::Color(135, 206, 250);
            onlineColor = sf::Color(144, 238, 144);
            offlineColor = sf::Color(211, 211, 211);
            break;
            
        case 1: // Dark Mode - Soft Purple/Pink
            bgColor = sf::Color(45, 35, 55);
            panelColor = sf::Color(60, 50, 70);
            accentColor = sf::Color(198, 160, 246);
            textColor = sf::Color(230, 220, 240);
            secondaryTextColor = sf::Color(180, 170, 190);
            buttonColor = sf::Color(138, 108, 168);
            buttonHoverColor = sf::Color(168, 138, 198);
            onlineColor = sf::Color(144, 238, 144);
            offlineColor = sf::Color(120, 110, 130);
            break;
            
        case 2: // Ocean - Soft Aqua
            bgColor = sf::Color(224, 247, 250);
            panelColor = sf::Color(240, 252, 255);
            accentColor = sf::Color(127, 219, 255);
            textColor = sf::Color(0, 77, 99);
            secondaryTextColor = sf::Color(70, 130, 150);
            buttonColor = sf::Color(175, 238, 238);
            buttonHoverColor = sf::Color(127, 219, 255);
            onlineColor = sf::Color(152, 251, 152);
            offlineColor = sf::Color(176, 196, 222);
            break;
            
        case 3: // Forest - Soft Green
            bgColor = sf::Color(232, 245, 233);
            panelColor = sf::Color(248, 255, 248);
            accentColor = sf::Color(144, 238, 144);
            textColor = sf::Color(46, 82, 46);
            secondaryTextColor = sf::Color(85, 125, 85);
            buttonColor = sf::Color(189, 242, 189);
            buttonHoverColor = sf::Color(144, 238, 144);
            onlineColor = sf::Color(50, 205, 50);
            offlineColor = sf::Color(169, 169, 169);
            break;
            
        case 4: // Sunset - Soft Peach/Coral
            bgColor = sf::Color(255, 243, 235);
            panelColor = sf::Color(255, 250, 245);
            accentColor = sf::Color(255, 183, 153);
            textColor = sf::Color(102, 51, 51);
            secondaryTextColor = sf::Color(153, 102, 102);
            buttonColor = sf::Color(255, 218, 193);
            buttonHoverColor = sf::Color(255, 183, 153);
            onlineColor = sf::Color(255, 215, 0);
            offlineColor = sf::Color(210, 180, 140);
            break;
            
        case 5: // Neon - Soft Magenta/Cyan
            bgColor = sf::Color(240, 230, 245);
            panelColor = sf::Color(250, 245, 255);
            accentColor = sf::Color(218, 112, 214);
            textColor = sf::Color(75, 0, 130);
            secondaryTextColor = sf::Color(138, 43, 226);
            buttonColor = sf::Color(238, 174, 238);
            buttonHoverColor = sf::Color(218, 112, 214);
            onlineColor = sf::Color(0, 255, 127);
            offlineColor = sf::Color(200, 190, 210);
            break;
            
        case 6: // Cherry Blossom - Soft Pink
            bgColor = sf::Color(255, 240, 245);
            panelColor = sf::Color(255, 250, 252);
            accentColor = sf::Color(255, 182, 193);
            textColor = sf::Color(139, 69, 83);
            secondaryTextColor = sf::Color(199, 121, 137);
            buttonColor = sf::Color(255, 218, 224);
            buttonHoverColor = sf::Color(255, 182, 193);
            onlineColor = sf::Color(255, 192, 203);
            offlineColor = sf::Color(230, 200, 210);
            break;
            
        case 7: // Midnight - Soft Lavender
            bgColor = sf::Color(230, 230, 250);
            panelColor = sf::Color(245, 245, 255);
            accentColor = sf::Color(176, 196, 222);
            textColor = sf::Color(72, 61, 139);
            secondaryTextColor = sf::Color(123, 104, 238);
            buttonColor = sf::Color(216, 216, 240);
            buttonHoverColor = sf::Color(176, 196, 222);
            onlineColor = sf::Color(186, 255, 201);
            offlineColor = sf::Color(192, 192, 192);
            break;
            
        default:
            setTheme(0);
            break;
    }
}

/*void FriendSystemGUI::initializeButtons() {
    menuButtons.clear();
    
    // Main menu buttons
    std::vector<std::string> labels = {
        "View Friends",
        "Send Friend Request",
        "Pending Requests",
        "Mutual Friends",
        "Search User",
        "Back to Menu"
    };
    
    float startY = 200;
    float spacing = 80;
    
    for (size_t i = 0; i < labels.size(); i++) {
        FriendButton btn;
        btn.shape.setSize(sf::Vector2f(400, 60));
        btn.shape.setPosition(250, startY + i * spacing);
        btn.shape.setFillColor(buttonColor);
        btn.shape.setOutlineColor(accentColor);
        btn.shape.setOutlineThickness(2);
        
        btn.text.setFont(font);
        btn.text.setString(labels[i]);
        btn.text.setCharacterSize(24);
        btn.text.setFillColor(textColor);
        
        sf::FloatRect textBounds = btn.text.getLocalBounds();
        btn.text.setPosition(
            450 - textBounds.width / 2,
            startY + i * spacing + 15
        );
        
        menuButtons.push_back(btn);
    }
}*/

void FriendSystemGUI::loadFriendsList() {
    friendsList.clear();
    FriendNode* head = nullptr;
    friendSystem->loadFriends(player->getUsername(), head);
    
    FriendNode* current = head;
    while (current) {
        // Check if friend is "online" (for demo, random or check last active)
        bool online = (rand() % 2 == 0);
        
        // Load friend's score
        int score = 0;
        std::ifstream in("data/users.txt");
        std::string line;
        while (getline(in, line)) {
            size_t p1 = line.find(",");
            size_t p2 = line.find(",", p1 + 1);
            size_t p4 = line.find(",", p2 + 1);
            size_t p5 = line.find(",", p4 + 1);
            
            if (p1 != std::string::npos && p2 != std::string::npos) {
                std::string uname = line.substr(p1 + 1, p2 - p1 - 1);
                if (uname == current->name && p5 != std::string::npos) {
                    try {
                        std::string scoreStr = line.substr(p4 + 1, p5 - p4 - 1);
                        score = std::stoi(scoreStr);
                    } catch(...) { score = 0; }
                    break;
                }
            }
        }
        in.close();
        
        friendsList.push_back(FriendEntry(current->name, online, score));
        current = current->next;
    }
    
    // Sort by online status, then score
    std::sort(friendsList.begin(), friendsList.end(), 
        [](const FriendEntry& a, const FriendEntry& b) {
            if (a.isOnline != b.isOnline) return a.isOnline > b.isOnline;
            return a.score > b.score;
        });
}

void FriendSystemGUI::loadPendingRequests() {
    pendingRequests.clear();
    
    std::ifstream in("data/requests.txt");
    std::string line;
    while (getline(in, line)) {
        if (line.rfind(player->getUsername() + ":", 0) == 0) {
            std::string requests = line.substr(player->getUsername().length() + 1);
            std::stringstream ss(requests);
            std::string name;
            while (getline(ss, name, ',')) {
                if (!name.empty()) {
                    pendingRequests.push_back(name);
                }
            }
            break;
        }
    }
    in.close();
}

void FriendSystemGUI::drawBackground() {
    sf::RectangleShape bg(sf::Vector2f(window.getSize().x, window.getSize().y));
    bg.setFillColor(bgColor);
    window.draw(bg);
}

void FriendSystemGUI::drawHeader(const std::string& title) {
    // Header panel
    sf::RectangleShape header(sf::Vector2f(900, 100));
    header.setPosition(0, 0);
    header.setFillColor(panelColor);
    
    sf::RectangleShape headerAccent(sf::Vector2f(900, 5));
    headerAccent.setPosition(0, 95);
    headerAccent.setFillColor(accentColor);
    
    window.draw(header);
    window.draw(headerAccent);
    
    // Title
    sf::Text titleText(title, font, 40);
    titleText.setFillColor(textColor);
    titleText.setStyle(sf::Text::Bold);
    
    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setPosition(450 - titleBounds.width / 2, 25);
    
    window.draw(titleText);
}

/*void FriendSystemGUI::drawMainMenu() {
    drawHeader("👥 Friends System");
    
    // Draw buttons
    for (auto& btn : menuButtons) {
        window.draw(btn.shape);
        window.draw(btn.text);
    }
}
*/
void FriendSystemGUI::drawFriendsList() {
    drawHeader("👥 My Friends");
    
    // Friends panel
    sf::RectangleShape panel(sf::Vector2f(800, 600));
    panel.setPosition(50, 130);
    panel.setFillColor(panelColor);
    panel.setOutlineColor(accentColor);
    panel.setOutlineThickness(3);
    window.draw(panel);
    
    if (friendsList.empty()) {
        sf::Text emptyText("No friends yet. Send some friend requests!", font, 24);
        emptyText.setFillColor(secondaryTextColor);
        sf::FloatRect bounds = emptyText.getLocalBounds();
        emptyText.setPosition(450 - bounds.width / 2, 350);
        window.draw(emptyText);
    } else {
        float startY = 150 - scrollOffset;
        float entryHeight = 80;
        
        for (size_t i = 0; i < friendsList.size(); i++) {
            float yPos = startY + i * entryHeight;
            
            if (yPos < 130 || yPos > 680) continue; // Clipping
            
            // Friend entry background
            sf::RectangleShape entryBg(sf::Vector2f(760, 70));
            entryBg.setPosition(70, yPos);
            entryBg.setFillColor(i % 2 == 0 ? 
                sf::Color(panelColor.r - 10, panelColor.g - 10, panelColor.b - 10) : 
                panelColor);
            window.draw(entryBg);
            
            // Online status indicator
            sf::CircleShape statusDot(8);
            statusDot.setPosition(90, yPos + 28);
            statusDot.setFillColor(friendsList[i].isOnline ? onlineColor : offlineColor);
            window.draw(statusDot);
            
            // Username
            sf::Text nameText(friendsList[i].username, font, 22);
            nameText.setPosition(120, yPos + 10);
            nameText.setFillColor(textColor);
            nameText.setStyle(sf::Text::Bold);
            window.draw(nameText);
            
            // Status
            std::string status = friendsList[i].isOnline ? "Online" : "Offline";
            sf::Text statusText(status, font, 16);
            statusText.setPosition(120, yPos + 40);
            statusText.setFillColor(secondaryTextColor);
            window.draw(statusText);
            
            // Score
            std::stringstream ss;
            ss << "Score: " << friendsList[i].score;
            sf::Text scoreText(ss.str(), font, 18);
            scoreText.setPosition(650, yPos + 25);
            scoreText.setFillColor(textColor);
            window.draw(scoreText);
        }
    }
    
    // Back button
    sf::RectangleShape backBtn(sf::Vector2f(200, 50));
    backBtn.setPosition(350, 750);
    backBtn.setFillColor(buttonColor);
    backBtn.setOutlineColor(accentColor);
    backBtn.setOutlineThickness(2);
    window.draw(backBtn);
    
    sf::Text backText("Back", font, 24);
    backText.setFillColor(textColor);
    sf::FloatRect backBounds = backText.getLocalBounds();
    backText.setPosition(450 - backBounds.width / 2, 760);
    window.draw(backText);
}

void FriendSystemGUI::drawSendRequest() {
    drawHeader("📤 Send Friend Request");
    
    // Panel
    sf::RectangleShape panel(sf::Vector2f(700, 400));
    panel.setPosition(100, 200);
    panel.setFillColor(panelColor);
    panel.setOutlineColor(accentColor);
    panel.setOutlineThickness(3);
    window.draw(panel);
    
    // Instructions
    sf::Text instruction("Enter username to send friend request:", font, 22);
    instruction.setFillColor(textColor);
    instruction.setPosition(200, 250);
    window.draw(instruction);
    
    // Input box
    inputBox.setSize(sf::Vector2f(600, 50));
    inputBox.setPosition(150, 320);
    inputBox.setFillColor(sf::Color(255, 255, 255));
    inputBox.setOutlineColor(isTyping ? accentColor : secondaryTextColor);
    inputBox.setOutlineThickness(isTyping ? 3 : 2);
    window.draw(inputBox);
    
    // Input text
    sf::Text inputText(inputBuffer.empty() ? "username..." : inputBuffer, font, 24);
    inputText.setFillColor(inputBuffer.empty() ? secondaryTextColor : textColor);
    inputText.setPosition(170, 330);
    window.draw(inputText);
    
    // Send button
    sf::RectangleShape sendBtn(sf::Vector2f(250, 60));
    sendBtn.setPosition(200, 440);
    sendBtn.setFillColor(buttonColor);
    sendBtn.setOutlineColor(accentColor);
    sendBtn.setOutlineThickness(2);
    window.draw(sendBtn);
    
    sf::Text sendText("Send Request", font, 24);
    sendText.setFillColor(textColor);
    sf::FloatRect sendBounds = sendText.getLocalBounds();
    sendText.setPosition(325 - sendBounds.width / 2, 455);
    window.draw(sendText);
    
    // Back button
    sf::RectangleShape backBtn(sf::Vector2f(250, 60));
    backBtn.setPosition(450, 440);
    backBtn.setFillColor(buttonColor);
    backBtn.setOutlineColor(accentColor);
    backBtn.setOutlineThickness(2);
    window.draw(backBtn);
    
    sf::Text backText("Back", font, 24);
    backText.setFillColor(textColor);
    sf::FloatRect backBounds = backText.getLocalBounds();
    backText.setPosition(575 - backBounds.width / 2, 455);
    window.draw(backText);
}

void FriendSystemGUI::drawPendingRequests() {
    drawHeader("📥 Pending Friend Requests");
    
    loadPendingRequests();
    
    // Panel
    sf::RectangleShape panel(sf::Vector2f(800, 550));
    panel.setPosition(50, 130);
    panel.setFillColor(panelColor);
    panel.setOutlineColor(accentColor);
    panel.setOutlineThickness(3);
    window.draw(panel);
    
    if (pendingRequests.empty()) {
        sf::Text emptyText("No pending friend requests", font, 24);
        emptyText.setFillColor(secondaryTextColor);
        sf::FloatRect bounds = emptyText.getLocalBounds();
        emptyText.setPosition(450 - bounds.width / 2, 350);
        window.draw(emptyText);
    } else {
        float startY = 160;
        float entryHeight = 90;
        
        for (size_t i = 0; i < pendingRequests.size() && i < 5; i++) {
            float yPos = startY + i * entryHeight;
            
            // Entry background
            sf::RectangleShape entryBg(sf::Vector2f(760, 80));
            entryBg.setPosition(70, yPos);
            entryBg.setFillColor(i % 2 == 0 ? 
                sf::Color(panelColor.r - 10, panelColor.g - 10, panelColor.b - 10) : 
                panelColor);
            window.draw(entryBg);
            
            // Username
            sf::Text nameText(pendingRequests[i], font, 24);
            nameText.setPosition(100, yPos + 15);
            nameText.setFillColor(textColor);
            nameText.setStyle(sf::Text::Bold);
            window.draw(nameText);
            
            // Accept button
            sf::RectangleShape acceptBtn(sf::Vector2f(120, 40));
            acceptBtn.setPosition(550, yPos + 20);
            acceptBtn.setFillColor(sf::Color(144, 238, 144));
            acceptBtn.setOutlineColor(sf::Color(60, 179, 113));
            acceptBtn.setOutlineThickness(2);
            window.draw(acceptBtn);
            
            sf::Text acceptText("Accept", font, 18);
            acceptText.setFillColor(sf::Color(0, 100, 0));
            acceptText.setStyle(sf::Text::Bold);
            sf::FloatRect acceptBounds = acceptText.getLocalBounds();
            acceptText.setPosition(610 - acceptBounds.width / 2, yPos + 28);
            window.draw(acceptText);
            
            // Reject button
            sf::RectangleShape rejectBtn(sf::Vector2f(120, 40));
            rejectBtn.setPosition(690, yPos + 20);
            rejectBtn.setFillColor(sf::Color(255, 182, 193));
            rejectBtn.setOutlineColor(sf::Color(220, 20, 60));
            rejectBtn.setOutlineThickness(2);
            window.draw(rejectBtn);
            
            sf::Text rejectText("Reject", font, 18);
            rejectText.setFillColor(sf::Color(139, 0, 0));
            rejectText.setStyle(sf::Text::Bold);
            sf::FloatRect rejectBounds = rejectText.getLocalBounds();
            rejectText.setPosition(750 - rejectBounds.width / 2, yPos + 28);
            window.draw(rejectText);
        }
    }
    
    // Back button
    sf::RectangleShape backBtn(sf::Vector2f(200, 50));
    backBtn.setPosition(350, 720);
    backBtn.setFillColor(buttonColor);
    backBtn.setOutlineColor(accentColor);
    backBtn.setOutlineThickness(2);
    window.draw(backBtn);
    
    sf::Text backText("Back", font, 24);
    backText.setFillColor(textColor);
    sf::FloatRect backBounds = backText.getLocalBounds();
    backText.setPosition(450 - backBounds.width / 2, 730);
    window.draw(backText);
}

void FriendSystemGUI::drawSearchUser() {
    drawHeader("🔍 Search User");
    
    // Panel
    sf::RectangleShape panel(sf::Vector2f(700, 400));
    panel.setPosition(100, 200);
    panel.setFillColor(panelColor);
    panel.setOutlineColor(accentColor);
    panel.setOutlineThickness(3);
    window.draw(panel);
    
    // Instructions
    sf::Text instruction("Search for a user:", font, 22);
    instruction.setFillColor(textColor);
    instruction.setPosition(200, 250);
    window.draw(instruction);
    
    // Input box
    inputBox.setSize(sf::Vector2f(600, 50));
    inputBox.setPosition(150, 320);
    inputBox.setFillColor(sf::Color(255, 255, 255));
    inputBox.setOutlineColor(isTyping ? accentColor : secondaryTextColor);
    inputBox.setOutlineThickness(isTyping ? 3 : 2);
    window.draw(inputBox);
    
    // Input text
    sf::Text inputText(inputBuffer.empty() ? "username..." : inputBuffer, font, 24);
    inputText.setFillColor(inputBuffer.empty() ? secondaryTextColor : textColor);
    inputText.setPosition(170, 330);
    window.draw(inputText);
    
    // Result display
    if (!searchQuery.empty()) {
        if (friendSystem->userExists(searchQuery)) {
            sf::Text resultText("✓ User found: " + searchQuery, font, 20);
            resultText.setFillColor(sf::Color(0, 150, 0));
            resultText.setPosition(200, 400);
            window.draw(resultText);
            
            // Load user score
            int userScore = 0;
            std::ifstream in("data/users.txt");
            std::string line;
            while (getline(in, line)) {
                size_t p1 = line.find(",");
                size_t p2 = line.find(",", p1 + 1);
                size_t p4 = line.find(",", p2 + 1);
                size_t p5 = line.find(",", p4 + 1);
                
                if (p1 != std::string::npos && p2 != std::string::npos) {
                    std::string uname = line.substr(p1 + 1, p2 - p1 - 1);
                    if (uname == searchQuery && p5 != std::string::npos) {
                        try {
                            std::string scoreStr = line.substr(p4 + 1, p5 - p4 - 1);
                            userScore = std::stoi(scoreStr);
                        } catch(...) { userScore = 0; }
                        break;
                    }
                }
            }
            in.close();
            
            std::stringstream ss;
            ss << "Score: " << userScore;
            sf::Text scoreText(ss.str(), font, 18);
            scoreText.setFillColor(textColor);
            scoreText.setPosition(220, 430);
            window.draw(scoreText);
        } else {
            sf::Text resultText("✗ User not found", font, 20);
            resultText.setFillColor(sf::Color(150, 0, 0));
            resultText.setPosition(200, 400);
            window.draw(resultText);
        }
    }
    
    // Search button
    sf::RectangleShape searchBtn(sf::Vector2f(250, 60));
    searchBtn.setPosition(200, 500);
    searchBtn.setFillColor(buttonColor);
    searchBtn.setOutlineColor(accentColor);
    searchBtn.setOutlineThickness(2);
    window.draw(searchBtn);
    
    sf::Text searchText("Search", font, 24);
    searchText.setFillColor(textColor);
    sf::FloatRect searchBounds = searchText.getLocalBounds();
    searchText.setPosition(325 - searchBounds.width / 2, 515);
    window.draw(searchText);
    
    // Back button
    sf::RectangleShape backBtn(sf::Vector2f(250, 60));
    backBtn.setPosition(450, 500);
    backBtn.setFillColor(buttonColor);
    backBtn.setOutlineColor(accentColor);
    backBtn.setOutlineThickness(2);
    window.draw(backBtn);
    
    sf::Text backText("Back", font, 24);
    backText.setFillColor(textColor);
    sf::FloatRect backBounds = backText.getLocalBounds();
    backText.setPosition(575 - backBounds.width / 2, 515);
    window.draw(backText);
}

void FriendSystemGUI::drawStatusMessage() {
    if (messageTimer > 0) {
        sf::RectangleShape msgBox(sf::Vector2f(700, 60));
        msgBox.setPosition(100, 10);
        msgBox.setFillColor(accentColor);
        msgBox.setOutlineColor(textColor);
        msgBox.setOutlineThickness(2);
        window.draw(msgBox);
        
        sf::Text msgText(statusMessage, font, 20);
        msgText.setFillColor(sf::Color::White);
        msgText.setStyle(sf::Text::Bold);
        sf::FloatRect bounds = msgText.getLocalBounds();
        msgText.setPosition(450 - bounds.width / 2, 25);
        window.draw(msgText);
    }
}

void FriendSystemGUI::updateButtons(int mouseX, int mouseY) {
    for (auto& btn : menuButtons) {
        sf::FloatRect bounds = btn.shape.getGlobalBounds();
        if (bounds.contains(mouseX, mouseY)) {
            btn.isHovered = true;
            btn.shape.setFillColor(buttonHoverColor);
        } else {
            btn.isHovered = false;
            btn.shape.setFillColor(buttonColor);
        }
    }
}

/*void FriendSystemGUI::handleMainMenuClick(int x, int y) {
    for (size_t i = 0; i < menuButtons.size(); i++) {
        sf::FloatRect bounds = menuButtons[i].shape.getGlobalBounds();
        if (bounds.contains(x, y)) {
            switch(i) {
                case 0: currentState = VIEW_FRIENDS; loadFriendsList(); break;
                case 1: currentState = SEND_REQUEST; inputBuffer = ""; isTyping = false; break;
                case 2: currentState = PENDING_REQUESTS; loadPendingRequests(); break;
                case 3: currentState = MUTUAL_FRIENDS; inputBuffer = ""; isTyping = false; break;
                case 4: currentState = SEARCH_USER; inputBuffer = ""; isTyping = false; break;
                case 5: 
                    // Exit - set a flag or close
                    window.close();
                    break;
            }
            break;
        }
    }
}*/

void FriendSystemGUI::handleInput(sf::Event& event) {
    if (event.type == sf::Event::TextEntered) {
        if (event.text.unicode == 8) { // Backspace
            if (!inputBuffer.empty()) {
                inputBuffer.pop_back();
            }
        } else if (event.text.unicode == 13) { // Enter
            // Submit handled separately
        } else if (event.text.unicode < 128 && event.text.unicode >= 32) {
            if (inputBuffer.length() < 20) {
                inputBuffer += static_cast<char>(event.text.unicode);
            }
        }
    }
}

void FriendSystemGUI::showMessage(const std::string& msg) {
    statusMessage = msg;
    messageTimer = 3.0f;
}

/*int FriendSystemGUI::run() {
    sf::Clock clock;
    
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        
        if (messageTimer > 0) {
            messageTimer -= dt;
        }
        
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                return -1;
            }
            
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                if (currentState == MAIN_MENU) return 0;
                else currentState = MAIN_MENU;
            }
            
            if (currentState == SEND_REQUEST || currentState == MUTUAL_FRIENDS || currentState == SEARCH_USER) {
                if (event.type == sf::Event::MouseButtonPressed) {
                    sf::FloatRect inputBounds = inputBox.getGlobalBounds();
                    if (inputBounds.contains(event.mouseButton.x, event.mouseButton.y)) {
                        isTyping = true;
                    } else {
                        isTyping = false;
                    }
                }
                
                if (isTyping) {
                    handleInput(event);
                }
            }
            
            if (event.type == sf::Event::MouseButtonPressed) {
                int mx = event.mouseButton.x;
                int my = event.mouseButton.y;
                
                if (currentState == MAIN_MENU) {
                    handleMainMenuClick(mx, my);
                }
                else if (currentState == VIEW_FRIENDS) {
                    if (my > 750 && my < 800 && mx > 350 && mx < 550) {
                        currentState = MAIN_MENU;
                    }
                }
                else if (currentState == SEND_REQUEST) {
                    // Send button
                    if (my > 440 && my < 500 && mx > 200 && mx < 450) {
                        if (!inputBuffer.empty()) {
                            // Check if user exists
                            if (!friendSystem->userExists(inputBuffer)) {
                                showMessage("✗ User '" + inputBuffer + "' does not exist!");
                            }
                            // Check if trying to add yourself
                            else if (inputBuffer == player->getUsername()) {
                                showMessage("✗ You cannot send a friend request to yourself!");
                            }
                            // Check if already friends
                            else {
                                FriendNode* head = nullptr;
                                friendSystem->loadFriends(player->getUsername(), head);
                                bool alreadyFriends = false;
                                for (FriendNode* cur = head; cur; cur = cur->next) {
                                    if (cur->name == inputBuffer) {
                                        alreadyFriends = true;
                                        break;
                                    }
                                }
                                
                                if (alreadyFriends) {
                                    showMessage("✗ You are already friends with " + inputBuffer);
                                } else {
                                    // Check if request already sent
                                    bool alreadySent = false;
                                    std::ifstream checkFile("data/requests.txt");
                                    std::string line;
                                    while (getline(checkFile, line)) {
                                        if (line.rfind(inputBuffer + ":", 0) == 0) {
                                            std::string requests = line.substr(inputBuffer.length() + 1);
                                            if (requests.find(player->getUsername()) != std::string::npos) {
                                                alreadySent = true;
                                                break;
                                            }
                                        }
                                    }
                                    checkFile.close();
                                    
                                    if (alreadySent) {
                                        showMessage("✗ Friend request already sent to " + inputBuffer);
                                    } else {
                                        // Send the request
                                        if (friendSystem->sendFriendRequest(player->getUsername(), inputBuffer)) {
                                            showMessage("✓ Friend request sent to " + inputBuffer + "!");
                                            inputBuffer = "";
                                            isTyping = false;
                                        } else {
                                            showMessage("✗ Failed to send friend request");
                                        }
                                    }
                                }
                            }
                        } else {
                            showMessage("✗ Please enter a username");
                        }
                    }
                    // Back button
                    if (my > 440 && my < 500 && mx > 450 && mx < 700) {
                        currentState = MAIN_MENU;
                        inputBuffer = "";
                        isTyping = false;
                    }
                }
                else if (currentState == PENDING_REQUESTS) {
                    // Accept/Reject buttons
                    float startY = 160;
                    float entryHeight = 90;
                    
                    for (size_t i = 0; i < pendingRequests.size() && i < 5; i++) {
                        float yPos = startY + i * entryHeight;
                        
                        // Accept button
                        if (my > yPos + 20 && my < yPos + 60 && mx > 550 && mx < 670) {
                            friendSystem->acceptFriendRequest(player->getUsername(), pendingRequests[i]);
                            showMessage("✓ Accepted friend request from " + pendingRequests[i]);
                            player->loadFriendsFromFile();
                            loadPendingRequests();
                            loadFriendsList();
                            break;
                        }
                        
                        // Reject button
                        if (my > yPos + 20 && my < yPos + 60 && mx > 690 && mx < 810) {
                            friendSystem->rejectFriendRequest(player->getUsername(), pendingRequests[i]);
                            showMessage("✗ Rejected friend request from " + pendingRequests[i]);
                            loadPendingRequests();
                            break;
                        }
                    }
                    
                    // Back button
                    if (my > 720 && my < 770 && mx > 350 && mx < 550) {
                        currentState = MAIN_MENU;
                    }
                }
                else if (currentState == MUTUAL_FRIENDS) {
                    // Input box click
                    if (my > 260 && my < 310 && mx > 150 && mx < 750) {
                        isTyping = true;
                    } else {
                        isTyping = false;
                    }
                    
                    // Search button
                    if (my > 560 && my < 620 && mx > 200 && mx < 450) {
                        if (!inputBuffer.empty()) {
                            if (!friendSystem->userExists(inputBuffer)) {
                                showMessage("✗ User '" + inputBuffer + "' does not exist!");
                            } else if (inputBuffer == player->getUsername()) {
                                showMessage("✗ Cannot search mutual friends with yourself!");
                            } else {
                                searchQuery = inputBuffer;
                                showMessage("Showing mutual friends with " + inputBuffer);
                            }
                        }
                    }
                    
                    // Back button
                    if (my > 560 && my < 620 && mx > 450 && mx < 700) {
                        currentState = MAIN_MENU;
                        inputBuffer = "";
                        searchQuery = "";
                        isTyping = false;
                    }
                }
                else if (currentState == SEARCH_USER) {
                    // Input box click
                    if (my > 320 && my < 370 && mx > 150 && mx < 750) {
                        isTyping = true;
                    } else {
                        isTyping = false;
                    }
                    
                    // Search button
                    if (my > 500 && my < 560 && mx > 200 && mx < 450) {
                        if (!inputBuffer.empty()) {
                            searchQuery = inputBuffer;
                            if (friendSystem->userExists(inputBuffer)) {
                                showMessage("✓ Found user: " + inputBuffer);
                            } else {
                                showMessage("✗ User not found");
                            }
                        }
                    }
                    
                    // Back button
                    if (my > 500 && my < 560 && mx > 450 && mx < 700) {
                        currentState = MAIN_MENU;
                        inputBuffer = "";
                        searchQuery = "";
                        isTyping = false;
                    }
                }
            }
        }
        
        // Update hover states
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        if (currentState == MAIN_MENU) {
            updateButtons(mousePos.x, mousePos.y);
        }
        
        // Draw
        window.clear(bgColor);
        drawBackground();
        
        switch(currentState) {
            case MAIN_MENU:
                drawMainMenu();
                break;
            case VIEW_FRIENDS:
                drawFriendsList();
                break;
            case SEND_REQUEST:
                drawSendRequest();
                break;
            case PENDING_REQUESTS:
                drawPendingRequests();
                break;
          //  case MUTUAL_FRIENDS:
           //     drawMutualFriends();
            //    break;
            case SEARCH_USER:
                drawSearchUser();
                break;
            default:
                drawMainMenu();
                break;
        }
        
        drawStatusMessage();
        
        window.display();
    }
    
    return 0;
}
*/
void FriendSystemGUI::onUserLogin() {
    if (!hasCheckedLoginRequests) {
        checkPendingRequestsOnLogin();
        hasCheckedLoginRequests = true;
    }
}

void FriendSystemGUI::checkPendingRequestsOnLogin() {
    pendingRequests.clear();
    unreadRequestCount = 0;
    
    std::ifstream in("data/requests.txt");
    std::string line;
    
    while (getline(in, line)) {
        if (line.rfind(player->getUsername() + ":", 0) == 0) {
            std::string requests = line.substr(player->getUsername().length() + 1);
            std::stringstream ss(requests);
            std::string name;
            
            while (getline(ss, name, ',')) {
                if (!name.empty()) {
                    pendingRequests.push_back(name);
                    unreadRequestCount++;
                }
            }
            break;
        }
    }
    in.close();
    
    // Show notification if there are pending requests
    if (unreadRequestCount > 0) {
        std::stringstream msg;
        msg << "🔔 You have " << unreadRequestCount << " pending friend request";
        if (unreadRequestCount > 1) msg << "s";
        msg << "!";
        
        addNotification(msg.str(), sf::Color(100, 200, 255));
        
        // Also show individual notifications for each request
        for (const auto& requester : pendingRequests) {
            addNotification("📨 Friend request from: " + requester, 
                          sf::Color(150, 220, 150));
        }
    }
}

void FriendSystemGUI::addNotification(const std::string& msg, sf::Color color) {
    notifications.push_back(Notification(msg, 5.0f, color));
}

void FriendSystemGUI::updateNotifications(float dt) {
    for (auto it = notifications.begin(); it != notifications.end(); ) {
        it->timer -= dt;
        if (it->timer <= 0) {
            it = notifications.erase(it);
        } else {
            ++it;
        }
    }
}

void FriendSystemGUI::drawNotifications() {
    float yOffset = 120;
    float spacing = 70;
    
    for (size_t i = 0; i < notifications.size(); i++) {
        const auto& notif = notifications[i];
        
        // Fade out effect
        float alpha = std::min(1.0f, notif.timer);
        if (notif.timer < 1.0f) {
            alpha = notif.timer;
        }
        
        sf::Color bgColor = notif.color;
        bgColor.a = static_cast<sf::Uint8>(200 * alpha);
        
        sf::RectangleShape notifBox(sf::Vector2f(700, 55));
        notifBox.setPosition(100, yOffset + i * spacing);
        notifBox.setFillColor(bgColor);
        notifBox.setOutlineColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(255 * alpha)));
        notifBox.setOutlineThickness(2);
        window.draw(notifBox);
        
        sf::Text notifText(notif.message, font, 18);
        notifText.setFillColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(255 * alpha)));
        notifText.setStyle(sf::Text::Bold);
        notifText.setPosition(120, yOffset + i * spacing + 15);
        window.draw(notifText);
    }
}

void FriendSystemGUI::initializeButtons() {
    menuButtons.clear();
    
    std::vector<std::string> labels = {
        "View Friends",
        "Send Friend Request",
        "Pending Requests",  // Will show badge if unread
        "Mutual Friends",
        "Search User",
        "Back to Menu"
    };
    
    float startY = 200;
    float spacing = 80;
    
    for (size_t i = 0; i < labels.size(); i++) {
        FriendButton btn;
        btn.shape.setSize(sf::Vector2f(400, 60));
        btn.shape.setPosition(250, startY + i * spacing);
        btn.shape.setFillColor(buttonColor);
        btn.shape.setOutlineColor(accentColor);
        btn.shape.setOutlineThickness(2);
        
        btn.text.setFont(font);
        btn.text.setString(labels[i]);
        btn.text.setCharacterSize(24);
        btn.text.setFillColor(textColor);
        
        sf::FloatRect textBounds = btn.text.getLocalBounds();
        btn.text.setPosition(
            450 - textBounds.width / 2,
            startY + i * spacing + 15
        );
        
        menuButtons.push_back(btn);
    }
}

void FriendSystemGUI::drawMainMenu() {
    drawHeader("👥 Friends System");
    
    // Draw buttons
    for (size_t i = 0; i < menuButtons.size(); i++) {
        window.draw(menuButtons[i].shape);
        window.draw(menuButtons[i].text);
        
        // Draw notification badge on "Pending Requests" button
        if (i == 2 && unreadRequestCount > 0) {
            sf::CircleShape badge(18);
            badge.setPosition(620, menuButtons[i].shape.getPosition().y + 5);
            badge.setFillColor(sf::Color(255, 80, 80));
            badge.setOutlineColor(sf::Color(200, 40, 40));
            badge.setOutlineThickness(2);
            window.draw(badge);
            
            std::stringstream ss;
            ss << unreadRequestCount;
            sf::Text badgeText(ss.str(), font, 16);
            badgeText.setFillColor(sf::Color::White);
            badgeText.setStyle(sf::Text::Bold);
            
            sf::FloatRect bounds = badgeText.getLocalBounds();
            badgeText.setPosition(
                638 - bounds.width / 2,
                menuButtons[i].shape.getPosition().y + 16
            );
            window.draw(badgeText);
        }
    }
}

void FriendSystemGUI::handleMainMenuClick(int x, int y) {
    for (size_t i = 0; i < menuButtons.size(); i++) {
        sf::FloatRect bounds = menuButtons[i].shape.getGlobalBounds();
        if (bounds.contains(x, y)) {
            switch(i) {
                case 0: 
                    currentState = VIEW_FRIENDS; 
                    loadFriendsList(); 
                    break;
                case 1: 
                    currentState = SEND_REQUEST; 
                    inputBuffer = ""; 
                    isTyping = false; 
                    break;
                case 2: 
                    currentState = PENDING_REQUESTS; 
                    loadPendingRequests();
                    unreadRequestCount = 0; // Mark as read
                    break;
                case 3: 
                    currentState = MUTUAL_FRIENDS; 
                    inputBuffer = ""; 
                    isTyping = false; 
                    break;
                case 4: 
                    currentState = SEARCH_USER; 
                    inputBuffer = ""; 
                    isTyping = false; 
                    break;
                case 5: 
                    window.close();
                    break;
            }
            break;
        }
    }
}

int FriendSystemGUI::run() {
    sf::Clock clock;
    
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        
        if (messageTimer > 0) {
            messageTimer -= dt;
        }
        
        // Update notifications
        updateNotifications(dt);
        
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                return -1;
            }
            
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                if (currentState == MAIN_MENU) return 0;
                else currentState = MAIN_MENU;
            }
            
            if (currentState == SEND_REQUEST || currentState == MUTUAL_FRIENDS || currentState == SEARCH_USER) {
                if (event.type == sf::Event::MouseButtonPressed) {
                    sf::FloatRect inputBounds = inputBox.getGlobalBounds();
                    if (inputBounds.contains(event.mouseButton.x, event.mouseButton.y)) {
                        isTyping = true;
                    } else {
                        isTyping = false;
                    }
                }
                
                if (isTyping) {
                    handleInput(event);
                }
            }
            
            if (event.type == sf::Event::MouseButtonPressed) {
                int mx = event.mouseButton.x;
                int my = event.mouseButton.y;
                
                if (currentState == MAIN_MENU) {
                    handleMainMenuClick(mx, my);
                }
                else if (currentState == VIEW_FRIENDS) {
                    if (my > 750 && my < 800 && mx > 350 && mx < 550) {
                        currentState = MAIN_MENU;
                    }
                }
                else if (currentState == SEND_REQUEST) {
                    // Send button
                    if (my > 440 && my < 500 && mx > 200 && mx < 450) {
                        if (!inputBuffer.empty()) {
                            if (!friendSystem->userExists(inputBuffer)) {
                                showMessage("✗ User '" + inputBuffer + "' does not exist!");
                            }
                            else if (inputBuffer == player->getUsername()) {
                                showMessage("✗ You cannot send a friend request to yourself!");
                            }
                            else {
                                FriendNode* head = nullptr;
                                friendSystem->loadFriends(player->getUsername(), head);
                                bool alreadyFriends = false;
                                for (FriendNode* cur = head; cur; cur = cur->next) {
                                    if (cur->name == inputBuffer) {
                                        alreadyFriends = true;
                                        break;
                                    }
                                }
                                
                                if (alreadyFriends) {
                                    showMessage("✗ You are already friends with " + inputBuffer);
                                } else {
                                    bool alreadySent = false;
                                    std::ifstream checkFile("data/requests.txt");
                                    std::string line;
                                    while (getline(checkFile, line)) {
                                        if (line.rfind(inputBuffer + ":", 0) == 0) {
                                            std::string requests = line.substr(inputBuffer.length() + 1);
                                            if (requests.find(player->getUsername()) != std::string::npos) {
                                                alreadySent = true;
                                                break;
                                            }
                                        }
                                    }
                                    checkFile.close();
                                    
                                    if (alreadySent) {
                                        showMessage("✗ Friend request already sent to " + inputBuffer);
                                    } else {
                                        if (friendSystem->sendFriendRequest(player->getUsername(), inputBuffer)) {
                                            showMessage("✓ Friend request sent to " + inputBuffer + "!");
                                            inputBuffer = "";
                                            isTyping = false;
                                        } else {
                                            showMessage("✗ Failed to send friend request");
                                        }
                                    }
                                }
                            }
                        } else {
                            showMessage("✗ Please enter a username");
                        }
                    }
                    // Back button
                    if (my > 440 && my < 500 && mx > 450 && mx < 700) {
                        currentState = MAIN_MENU;
                        inputBuffer = "";
                        isTyping = false;
                    }
                }
                else if (currentState == PENDING_REQUESTS) {
                    float startY = 160;
                    float entryHeight = 90;
                    
                    for (size_t i = 0; i < pendingRequests.size() && i < 5; i++) {
                        float yPos = startY + i * entryHeight;
                        
                        // Accept button
                        if (my > yPos + 20 && my < yPos + 60 && mx > 550 && mx < 670) {
                            friendSystem->acceptFriendRequest(player->getUsername(), pendingRequests[i]);
                            addNotification("✓ You are now friends with " + pendingRequests[i] + "!", 
                                          sf::Color(100, 255, 100));
                            player->loadFriendsFromFile();
                            loadPendingRequests();
                            loadFriendsList();
                            unreadRequestCount = pendingRequests.size();
                            break;
                        }
                        
                        // Reject button
                        if (my > yPos + 20 && my < yPos + 60 && mx > 690 && mx < 810) {
                            addNotification("✗ Rejected request from " + pendingRequests[i], 
                                          sf::Color(255, 150, 150));
                            friendSystem->rejectFriendRequest(player->getUsername(), pendingRequests[i]);
                            loadPendingRequests();
                            unreadRequestCount = pendingRequests.size();
                            break;
                        }
                    }
                    
                    // Back button
                    if (my > 720 && my < 770 && mx > 350 && mx < 550) {
                        currentState = MAIN_MENU;
                    }
                }
                else if (currentState == MUTUAL_FRIENDS) {
                    if (my > 260 && my < 310 && mx > 150 && mx < 750) {
                        isTyping = true;
                    } else {
                        isTyping = false;
                    }
                    
                    if (my > 560 && my < 620 && mx > 200 && mx < 450) {
                        if (!inputBuffer.empty()) {
                            if (!friendSystem->userExists(inputBuffer)) {
                                showMessage("✗ User '" + inputBuffer + "' does not exist!");
                            } else if (inputBuffer == player->getUsername()) {
                                showMessage("✗ Cannot search mutual friends with yourself!");
                            } else {
                                searchQuery = inputBuffer;
                                showMessage("Showing mutual friends with " + inputBuffer);
                            }
                        }
                    }
                    
                    if (my > 560 && my < 620 && mx > 450 && mx < 700) {
                        currentState = MAIN_MENU;
                        inputBuffer = "";
                        searchQuery = "";
                        isTyping = false;
                    }
                }
                else if (currentState == SEARCH_USER) {
                    if (my > 320 && my < 370 && mx > 150 && mx < 750) {
                        isTyping = true;
                    } else {
                        isTyping = false;
                    }
                    
                    if (my > 500 && my < 560 && mx > 200 && mx < 450) {
                        if (!inputBuffer.empty()) {
                            searchQuery = inputBuffer;
                            if (friendSystem->userExists(inputBuffer)) {
                                showMessage("✓ Found user: " + inputBuffer);
                            } else {
                                showMessage("✗ User not found");
                            }
                        }
                    }
                    
                    if (my > 500 && my < 560 && mx > 450 && mx < 700) {
                        currentState = MAIN_MENU;
                        inputBuffer = "";
                        searchQuery = "";
                        isTyping = false;
                    }
                }
            }
        }
        
        // Update hover states
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        if (currentState == MAIN_MENU) {
            updateButtons(mousePos.x, mousePos.y);
        }
        
        // Draw
        window.clear(bgColor);
        drawBackground();
        
        switch(currentState) {
            case MAIN_MENU:
                drawMainMenu();
                break;
            case VIEW_FRIENDS:
                drawFriendsList();
                break;
            case SEND_REQUEST:
                drawSendRequest();
                break;
            case PENDING_REQUESTS:
                drawPendingRequests();
                break;
            case SEARCH_USER:
                drawSearchUser();
                break;
            default:
                drawMainMenu();
                break;
        }
        
        drawStatusMessage();
        drawNotifications(); // Draw floating notifications
        
        window.display();
    }
    
    return 0;
}