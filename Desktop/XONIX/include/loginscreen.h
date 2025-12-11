#ifndef LOGINSCREEN_H
#define LOGINSCREEN_H

#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"

// Simple SHA-256 hash for password storage
// In production, use bcrypt or Argon2
class PasswordHasher {
public:
    static std::string hashPassword(const std::string& password);
    static bool verifyPassword(const std::string& password, const std::string& hash);
private:
    static std::string sha256(const std::string& input);
};

class LoginScreen
{
private:
    sf::RenderWindow window;
    sf::Font font;
    
    // UI Elements
    sf::Text titleText;
    sf::Text usernameLabel;
    sf::Text passwordLabel;
    sf::Text confirmLabel;
    sf::Text emailLabel;
    sf::Text messageText;
    sf::Text toggleModeText;
    sf::Text submitButtonText;
    sf::Text cancelButtonText;
    
    // Input fields
    std::string usernameInput;
    std::string passwordInput;
    std::string confirmPasswordInput;
    std::string emailInput;
    
    // Visual elements
    sf::RectangleShape usernameBox;
    sf::RectangleShape passwordBox;
    sf::RectangleShape confirmBox;
    sf::RectangleShape emailBox;
    sf::RectangleShape submitButton;
    sf::RectangleShape cancelButton;
    sf::RectangleShape toggleButton;
    
    // State
    enum class Mode { LOGIN, REGISTER };
    enum class InputField { NONE, USERNAME, PASSWORD, CONFIRM, EMAIL };
    
    Mode currentMode;
    InputField activeField;
    bool loginSuccessful;
    std::string loggedInUsername;
    
    // Password visibility
    bool showPassword;
    sf::RectangleShape togglePasswordButton;
    sf::Text togglePasswordText;
    
    // Colors
    sf::Color bgColor;
    sf::Color boxColor;
    sf::Color activeBoxColor;
    sf::Color buttonColor;
    sf::Color buttonHoverColor;
    sf::Color textColor;
    sf::Color errorColor;
    sf::Color successColor;
    
    // Helper methods
    void initializeUI();
    void handleTextInput(sf::Uint32 unicode);
    void handleMouseClick(int x, int y, Player& player);
    void handleSubmit(Player& player);
    void switchMode();
    void setMessage(const std::string& msg, bool isError = false);
    void draw();
    bool isPointInRect(int x, int y, const sf::RectangleShape& rect);
    std::string maskPassword(const std::string& password);
    
    // Validation
    bool validateInputs(bool isRegistration);
    bool isUsernameAvailable(const std::string& username);
    bool isEmailValid(const std::string& email);
    
public:
    LoginScreen();
    bool runUntilLogin(Player& player);
    std::string getLoggedInUsername() const { return loggedInUsername; }
};

#endif // LOGINSCREEN_H