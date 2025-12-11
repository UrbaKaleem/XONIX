#ifndef FRIENDSYSTEMGUI_H
#define FRIENDSYSTEMGUI_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Friendsystem.h"
#include "Themes.h"
#include "Player.h"

// Button structure for GUI elements
struct FriendButton {
    sf::RectangleShape shape;
    sf::Text text;
    bool isHovered;
    bool isActive;
    
    FriendButton() : isHovered(false), isActive(false) {}
};

// Friend entry for display
struct FriendEntry {
    std::string username;
    bool isOnline;
    int score;
    
    FriendEntry(std::string u = "", bool online = false, int s = 0) 
        : username(u), isOnline(online), score(s) {}
};
    
    // New notification system
    struct Notification {
        std::string message;
        float timer;
        sf::Color color;
        Notification(std::string m, float t, sf::Color c) 
            : message(m), timer(t), color(c) {}
    };
    
 

class FriendSystemGUI {
private:
    sf::RenderWindow& window;
    sf::Font& font;
    FriendSystem* friendSystem;
    Player* player;
    Themes* themes;
    
    // Current state
    enum State {
        MAIN_MENU,
        VIEW_FRIENDS,
        SEND_REQUEST,
        PENDING_REQUESTS,
        MUTUAL_FRIENDS,
        SEARCH_USER
    };
    State currentState;
    
    // Colors (theme-based pastel colors)
    sf::Color bgColor;
    sf::Color panelColor;
    sf::Color accentColor;
    sf::Color textColor;
    sf::Color secondaryTextColor;
    sf::Color buttonColor;
    sf::Color buttonHoverColor;
    sf::Color onlineColor;
    sf::Color offlineColor;
    
    // GUI elements
    std::vector<FriendButton> menuButtons;
    std::vector<FriendEntry> friendsList;
    std::vector<std::string> pendingRequests;
    std::string searchQuery;
    std::string statusMessage;
    float messageTimer;
       std::vector<Notification> notifications;
    bool hasCheckedLoginRequests;
    int unreadRequestCount;
    
    // New helper methods
    void checkPendingRequestsOnLogin();
    void addNotification(const std::string& msg, sf::Color color = sf::Color(100, 200, 100));
    void drawNotifications();
    void updateNotifications(float dt);
    
    
    // Input handling
    bool isTyping;
    std::string inputBuffer;
    sf::RectangleShape inputBox;
    
    // Scrolling
    float scrollOffset;
    float maxScroll;
    
    // Helper functions
    void initializeButtons();
    void loadFriendsList();
    void loadPendingRequests();
    void setThemeColors(int themeID);
    
    // Drawing functions
    void drawMainMenu();
    void drawFriendsList();
    void drawSendRequest();
    void drawPendingRequests();
    void drawMutualFriends();
    void drawSearchUser();
    void drawStatusMessage();
    void drawBackground();
    void drawHeader(const std::string& title);
    void drawInputBox(const std::string& placeholder, float x, float y);
    
    // Interaction functions
    void handleMainMenuClick(int x, int y);
    void handleFriendsListClick(int x, int y);
    void handlePendingClick(int x, int y);
    void handleInput(sf::Event& event);
    bool isButtonClicked(const FriendButton& btn, int x, int y);
    void updateButtons(int mouseX, int mouseY);
    
public:
    FriendSystemGUI(sf::RenderWindow& win, sf::Font& f, FriendSystem* fs, Player* p, Themes* t);
    
    // Main run function
    int run();
    
    // Set theme
    void setTheme(int themeID);
    
    // Show status message
    void showMessage(const std::string& msg);
       void onUserLogin();
    
    // Get unread request count for badge display
    int getUnreadRequestCount() const { return unreadRequestCount; }
};

#endif