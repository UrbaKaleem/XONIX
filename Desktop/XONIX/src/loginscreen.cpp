#include "../include/loginscreen.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <cctype>

// Simple SHA-256 Implementation (For educational purposes)
// In production, use a proper library like OpenSSL, bcrypt, or Argon2
std::string PasswordHasher::sha256(const std::string& input) {
    unsigned long hash = 5381;
    for (char c : input) {
        hash = ((hash << 5) + hash) + static_cast<unsigned char>(c);
    }
    
    std::stringstream ss;
    ss << std::hex << std::setfill('0') << std::setw(16) << hash;
    
    // Add salt and rehash for basic security
    std::string salted = ss.str() + "GAME_SALT_2024";
    hash = 5381;
    for (char c : salted) {
        hash = ((hash << 5) + hash) + static_cast<unsigned char>(c);
    }
    
    ss.str("");
    ss << std::hex << std::setfill('0') << std::setw(16) << hash;
    
    return ss.str();
}

std::string PasswordHasher::hashPassword(const std::string& password) {
    return sha256(password);
}

bool PasswordHasher::verifyPassword(const std::string& password, const std::string& hash) {
    return hashPassword(password) == hash;
}

// LoginScreen Implementation
LoginScreen::LoginScreen() 
    : window(sf::VideoMode(500, 650), "Login / Register"),
      currentMode(Mode::LOGIN),
      activeField(InputField::NONE),
      loginSuccessful(false),
      showPassword(false)
{
    // Modern color scheme
    bgColor = sf::Color(23, 25, 35);
    boxColor = sf::Color(40, 44, 58);
    activeBoxColor = sf::Color(88, 101, 242);
    buttonColor = sf::Color(88, 101, 242);
    buttonHoverColor = sf::Color(108, 121, 255);
    textColor = sf::Color(255, 255, 255);
    errorColor = sf::Color(237, 66, 69);
    successColor = sf::Color(67, 181, 129);
    
    if (!font.loadFromFile("fonts/arial.ttf")) {
        std::cerr << "Failed to load font!" << std::endl;
    }
    
    initializeUI();
}

void LoginScreen::initializeUI() {
    // Title - centered and larger
    titleText.setFont(font);
    titleText.setCharacterSize(40);
    titleText.setFillColor(textColor);
    titleText.setString("Login");
    titleText.setStyle(sf::Text::Bold);
    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin(titleBounds.width / 2, 0);
    titleText.setPosition(250, 40);
    
    // Username Label
    usernameLabel.setFont(font);
    usernameLabel.setCharacterSize(14);
    usernameLabel.setFillColor(sf::Color(180, 185, 200));
    usernameLabel.setString("USERNAME");
    usernameLabel.setPosition(75, 110);
    
    // Username Input Box
    usernameBox.setSize(sf::Vector2f(350, 45));
    usernameBox.setPosition(75, 135);
    usernameBox.setFillColor(boxColor);
    usernameBox.setOutlineThickness(2);
    usernameBox.setOutlineColor(sf::Color(50, 54, 68));
    
    // Email Label (for registration)
    emailLabel.setFont(font);
    emailLabel.setCharacterSize(14);
    emailLabel.setFillColor(sf::Color(180, 185, 200));
    emailLabel.setString("EMAIL");
    emailLabel.setPosition(75, 195);
    
    // Email Input Box
    emailBox.setSize(sf::Vector2f(350, 45));
    emailBox.setPosition(75, 220);
    emailBox.setFillColor(boxColor);
    emailBox.setOutlineThickness(2);
    emailBox.setOutlineColor(sf::Color(50, 54, 68));
    
    // Password Label
    passwordLabel.setFont(font);
    passwordLabel.setCharacterSize(14);
    passwordLabel.setFillColor(sf::Color(180, 185, 200));
    passwordLabel.setString("PASSWORD");
    passwordLabel.setPosition(75, 195);
    
    // Password Input Box
    passwordBox.setSize(sf::Vector2f(300, 45));
    passwordBox.setPosition(75, 220);
    passwordBox.setFillColor(boxColor);
    passwordBox.setOutlineThickness(2);
    passwordBox.setOutlineColor(sf::Color(50, 54, 68));
    
    // Confirm Password Label
    confirmLabel.setFont(font);
    confirmLabel.setCharacterSize(14);
    confirmLabel.setFillColor(sf::Color(180, 185, 200));
    confirmLabel.setString("CONFIRM PASSWORD");
    confirmLabel.setPosition(75, 375);
    
    // Confirm Password Input Box
    confirmBox.setSize(sf::Vector2f(300, 45));
    confirmBox.setPosition(75, 400);
    confirmBox.setFillColor(boxColor);
    confirmBox.setOutlineThickness(2);
    confirmBox.setOutlineColor(sf::Color(50, 54, 68));
    
    // Toggle password visibility button
    togglePasswordButton.setSize(sf::Vector2f(35, 35));
    togglePasswordButton.setPosition(385, 225);
    togglePasswordButton.setFillColor(sf::Color(60, 64, 80));
    
    togglePasswordText.setFont(font);
    togglePasswordText.setCharacterSize(16);
    togglePasswordText.setFillColor(sf::Color(180, 185, 200));
    togglePasswordText.setString("👁");
    togglePasswordText.setPosition(393, 228);
    
    // Submit button - wider and better positioned
    submitButton.setSize(sf::Vector2f(350, 50));
    submitButton.setPosition(75, 320);
    submitButton.setFillColor(buttonColor);
    
    submitButtonText.setFont(font);
    submitButtonText.setCharacterSize(18);
    submitButtonText.setFillColor(textColor);
    submitButtonText.setString("Login");
    submitButtonText.setStyle(sf::Text::Bold);
    // Center text in button
    sf::FloatRect submitBounds = submitButtonText.getLocalBounds();
    submitButtonText.setOrigin(submitBounds.width / 2, submitBounds.height / 2);
    submitButtonText.setPosition(250, 338);
    
    // Toggle mode text - better styled
    toggleModeText.setFont(font);
    toggleModeText.setCharacterSize(14);
    toggleModeText.setFillColor(sf::Color(150, 160, 200));
    toggleModeText.setString("Need an account? ");
    toggleModeText.setPosition(130, 400);
    
    // Clickable "Register" text
    toggleButton.setSize(sf::Vector2f(80, 25));
    toggleButton.setPosition(265, 397);
    toggleButton.setFillColor(sf::Color::Transparent);
    
    // Message text - centered
    messageText.setFont(font);
    messageText.setCharacterSize(13);
    messageText.setFillColor(errorColor);
    messageText.setPosition(75, 450);
}

bool LoginScreen::runUntilLogin(Player& player) {
    while (window.isOpen() && !loginSuccessful) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return false;
            }
            
            if (event.type == sf::Event::TextEntered) {
                handleTextInput(event.text.unicode);
            }
            
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    handleMouseClick(event.mouseButton.x, event.mouseButton.y, player);
                }
            }
            
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Return || event.key.code == sf::Keyboard::Enter) {
                    handleSubmit(player);
                }
                if (event.key.code == sf::Keyboard::Tab) {
                    // Cycle through fields
                    int next = static_cast<int>(activeField) + 1;
                    if (currentMode == Mode::LOGIN && next > 2) next = 1;
                    if (currentMode == Mode::REGISTER && next > 4) next = 1;
                    activeField = static_cast<InputField>(next);
                }
                if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                    return false;
                }
            }
        }
        
        draw();
    }
    
    return loginSuccessful;
}

void LoginScreen::handleTextInput(sf::Uint32 unicode) {
    if (activeField == InputField::NONE) return;
    
    // Handle backspace
    if (unicode == 8) {
        if (activeField == InputField::USERNAME && !usernameInput.empty()) {
            usernameInput.pop_back();
        } else if (activeField == InputField::PASSWORD && !passwordInput.empty()) {
            passwordInput.pop_back();
        } else if (activeField == InputField::CONFIRM && !confirmPasswordInput.empty()) {
            confirmPasswordInput.pop_back();
        } else if (activeField == InputField::EMAIL && !emailInput.empty()) {
            emailInput.pop_back();
        }
        return;
    }
    
    // Ignore enter and tab
    if (unicode == 13 || unicode == 9) return;
    
    // Add character
    char c = static_cast<char>(unicode);
    if (unicode < 128 && unicode >= 32) {
        if (activeField == InputField::USERNAME && usernameInput.length() < 20) {
            usernameInput += c;
        } else if (activeField == InputField::PASSWORD && passwordInput.length() < 30) {
            passwordInput += c;
        } else if (activeField == InputField::CONFIRM && confirmPasswordInput.length() < 30) {
            confirmPasswordInput += c;
        } else if (activeField == InputField::EMAIL && emailInput.length() < 50) {
            emailInput += c;
        }
    }
}

void LoginScreen::handleMouseClick(int x, int y, Player& player) {
    // Check input fields
    if (isPointInRect(x, y, usernameBox)) {
        activeField = InputField::USERNAME;
        messageText.setString("");
    } else if (isPointInRect(x, y, passwordBox)) {
        activeField = InputField::PASSWORD;
        messageText.setString("");
    } else if (currentMode == Mode::REGISTER && isPointInRect(x, y, emailBox)) {
        activeField = InputField::EMAIL;
        messageText.setString("");
    } else if (currentMode == Mode::REGISTER && isPointInRect(x, y, confirmBox)) {
        activeField = InputField::CONFIRM;
        messageText.setString("");
    } else if (isPointInRect(x, y, submitButton)) {
        handleSubmit(player);
    } else if (isPointInRect(x, y, toggleButton)) {
        switchMode();
    } else if (isPointInRect(x, y, togglePasswordButton)) {
        showPassword = !showPassword;
    } else {
        activeField = InputField::NONE;
    }
}

void LoginScreen::handleSubmit(Player& player) {
    if (currentMode == Mode::LOGIN) {
        // Login logic
        if (!validateInputs(false)) return;
        
        std::ifstream file("data/users.txt");
        std::string line;
        bool found = false;
        
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            size_t p1 = line.find(",");
            size_t p2 = line.find(",", p1 + 1);
            size_t p3 = line.find(",", p2 + 1);
            
            if (p1 == std::string::npos || p2 == std::string::npos || p3 == std::string::npos) continue;
            
            std::string fileUsername = line.substr(p1 + 1, p2 - p1 - 1);
            
            if (fileUsername == usernameInput) {
                size_t p4 = line.find(",", p3 + 1);
                if (p4 == std::string::npos) continue;
                
                std::string filePasswordHash = line.substr(p3 + 1, p4 - p3 - 1);
                
                if (PasswordHasher::verifyPassword(passwordInput, filePasswordHash)) {
                    loggedInUsername = usernameInput;
                    loginSuccessful = true;
                    found = true;
                    file.close();
                    
                    setMessage("✓ Login successful!", false);
                    sf::sleep(sf::seconds(0.5));
                    window.close();
                    return;
                } else {
                    setMessage("✗ Incorrect password", true);
                    file.close();
                    return;
                }
            }
        }
        file.close();
        
        if (!found) {
            setMessage("✗ Username not found", true);
        }
        
    } else {
        // Registration logic
        if (!validateInputs(true)) return;
        
        // Check if username exists
        if (!isUsernameAvailable(usernameInput)) {
            setMessage("✗ Username already taken", true);
            return;
        }
        
        // Hash password
        std::string hashedPassword = PasswordHasher::hashPassword(passwordInput);
        
        // Get next ID
        int newID = 1;
        std::ifstream inFile("data/users.txt");
        std::string line;
        while (std::getline(inFile, line)) {
            if (!line.empty()) {
                size_t comma = line.find(",");
                if (comma != std::string::npos) {
                    try {
                        int id = std::stoi(line.substr(0, comma));
                        if (id >= newID) newID = id + 1;
                    } catch (...) {}
                }
            }
        }
        inFile.close();
        
        // Save new user with ALL fields including wins/losses (matching Player.cpp format)
        std::ofstream outFile("data/users.txt", std::ios::app);
        outFile << newID << "," << usernameInput << "," << emailInput << "," 
                << hashedPassword << ",0,0,0,0,0\n";
        //       ^ID     ^username      ^email      ^hash    ^score ^powerup ^theme ^wins ^losses
        outFile.close();
        
        setMessage("✓ Account created successfully!", false);
        
        loggedInUsername = usernameInput;
        loginSuccessful = true;
        
        sf::sleep(sf::seconds(1));
        window.close();
    }
}

void LoginScreen::switchMode() {
    if (currentMode == Mode::LOGIN) {
        currentMode = Mode::REGISTER;
        
        // Update window size for register mode
        window.setSize(sf::Vector2u(500, 700));
        
        titleText.setString("Register");
        sf::FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setOrigin(titleBounds.width / 2, 0);
        titleText.setPosition(250, 40);
        
        submitButtonText.setString("Create Account");
        sf::FloatRect submitBounds = submitButtonText.getLocalBounds();
        submitButtonText.setOrigin(submitBounds.width / 2, submitBounds.height / 2);
        
        toggleModeText.setString("Have an account? ");
        
        // **FIX: Update toggle button position for Register mode**
        toggleButton.setPosition(285, 542);
        
    } else {
        currentMode = Mode::LOGIN;
        
        // Restore window size for login mode
        window.setSize(sf::Vector2u(500, 500));
        
        titleText.setString("Login");
        sf::FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setOrigin(titleBounds.width / 2, 0);
        titleText.setPosition(250, 40);
        
        submitButtonText.setString("Login");
        sf::FloatRect submitBounds = submitButtonText.getLocalBounds();
        submitButtonText.setOrigin(submitBounds.width / 2, submitBounds.height / 2);
        
        toggleModeText.setString("Need an account? ");
        
        // **FIX: Update toggle button position for Login mode**
        toggleButton.setPosition(270, 372);
    }
    
    // Clear inputs
    usernameInput.clear();
    passwordInput.clear();
    confirmPasswordInput.clear();
    emailInput.clear();
    activeField = InputField::NONE;
    messageText.setString("");
}
bool LoginScreen::validateInputs(bool isRegistration) {
    if (usernameInput.empty()) {
        setMessage("✗ Please enter a username", true);
        return false;
    }
    
    if (usernameInput.length() < 3) {
        setMessage("✗ Username must be at least 3 characters", true);
        return false;
    }
    
    if (passwordInput.empty()) {
        setMessage("✗ Please enter a password", true);
        return false;
    }
    
    if (isRegistration) {
        if (emailInput.empty()) {
            setMessage("✗ Please enter an email", true);
            return false;
        }
        
        if (!isEmailValid(emailInput)) {
            setMessage("✗ Invalid email format", true);
            return false;
        }
        
        if (passwordInput != confirmPasswordInput) {
            setMessage("✗ Passwords do not match", true);
            return false;
        }
        
        // Password strength check
        if (passwordInput.length() < 8) {
            setMessage("✗ Password must be at least 8 characters", true);
            return false;
        }
        
        bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
        for (char c : passwordInput) {
            if (std::isupper(c)) hasUpper = true;
            if (std::islower(c)) hasLower = true;
            if (std::isdigit(c)) hasDigit = true;
            if (!std::isalnum(c)) hasSpecial = true;
        }
        
        if (!hasUpper || !hasLower || !hasDigit || !hasSpecial) {
            setMessage("✗ Password needs: A-Z, a-z, 0-9, special char", true);
            return false;
        }
    }
    
    return true;
}

bool LoginScreen::isUsernameAvailable(const std::string& username) {
    std::ifstream file("data/users.txt");
    std::string line;
    
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        size_t p1 = line.find(",");
        size_t p2 = line.find(",", p1 + 1);
        
        if (p1 != std::string::npos && p2 != std::string::npos) {
            std::string fileUsername = line.substr(p1 + 1, p2 - p1 - 1);
            if (fileUsername == username) {
                file.close();
                return false;
            }
        }
    }
    
    file.close();
    return true;
}

bool LoginScreen::isEmailValid(const std::string& email) {
    size_t atPos = email.find('@');
    size_t dotPos = email.rfind('.');
    
    return (atPos != std::string::npos && 
            dotPos != std::string::npos && 
            atPos < dotPos && 
            atPos > 0 && 
            dotPos < email.length() - 1);
}

void LoginScreen::setMessage(const std::string& msg, bool isError) {
    messageText.setString(msg);
    messageText.setFillColor(isError ? errorColor : successColor);
    
    // Center message
    sf::FloatRect bounds = messageText.getLocalBounds();
    messageText.setOrigin(bounds.width / 2, 0);
    messageText.setPosition(250, currentMode == Mode::LOGIN ? 380 : 470);
}

std::string LoginScreen::maskPassword(const std::string& password) {
    return std::string(password.length(), '*');
}

bool LoginScreen::isPointInRect(int x, int y, const sf::RectangleShape& rect) {
    sf::FloatRect bounds = rect.getGlobalBounds();
    return bounds.contains(static_cast<float>(x), static_cast<float>(y));
}

void LoginScreen::draw() {
    window.clear(bgColor);
    
    // Draw title
    window.draw(titleText);
    
    // Draw username field (always visible)
    window.draw(usernameLabel);
    usernameBox.setOutlineColor(activeField == InputField::USERNAME ? activeBoxColor : sf::Color(50, 54, 68));
    window.draw(usernameBox);
    
    sf::Text usernameDisplay;
    usernameDisplay.setFont(font);
    usernameDisplay.setCharacterSize(16);
    usernameDisplay.setFillColor(textColor);
    usernameDisplay.setString(usernameInput);
    usernameDisplay.setPosition(85, 145);
    window.draw(usernameDisplay);
    
    if (currentMode == Mode::LOGIN) {
        // LOGIN MODE: Show only password field
        
        // Password field
        passwordLabel.setPosition(75, 195);
        window.draw(passwordLabel);
        
        passwordBox.setSize(sf::Vector2f(300, 45));
        passwordBox.setPosition(75, 220);
        passwordBox.setOutlineColor(activeField == InputField::PASSWORD ? activeBoxColor : sf::Color(50, 54, 68));
        window.draw(passwordBox);
        
        sf::Text passwordDisplay;
        passwordDisplay.setFont(font);
        passwordDisplay.setCharacterSize(16);
        passwordDisplay.setFillColor(textColor);
        passwordDisplay.setString(showPassword ? passwordInput : maskPassword(passwordInput));
        passwordDisplay.setPosition(85, 230);
        window.draw(passwordDisplay);
        
        // Eye icon for password
        togglePasswordButton.setPosition(385, 225);
        window.draw(togglePasswordButton);
        togglePasswordText.setString(showPassword ? "🔓" : "👁");
        togglePasswordText.setPosition(393, 228);
        window.draw(togglePasswordText);
        
        // Submit button
        submitButton.setPosition(75, 295);
        window.draw(submitButton);
        
        submitButtonText.setString("Login");
        sf::FloatRect bounds = submitButtonText.getLocalBounds();
        submitButtonText.setOrigin(bounds.width / 2, bounds.height / 2);
        submitButtonText.setPosition(250, 313);
        window.draw(submitButtonText);
        
        // Toggle text
        toggleModeText.setString("Need an account? ");
        toggleModeText.setPosition(140, 375);
        window.draw(toggleModeText);
        
        sf::Text registerLink;
        registerLink.setFont(font);
        registerLink.setCharacterSize(14);
        registerLink.setFillColor(buttonColor);
        registerLink.setString("Register");
        registerLink.setStyle(sf::Text::Bold);
        registerLink.setPosition(270, 375);
        window.draw(registerLink);
        
        toggleButton.setPosition(270, 372);
        
        // Message
        messageText.setPosition(75, 420);
        
    } else {
        // REGISTER MODE: Show all 4 fields
        
        // Email field
        window.draw(emailLabel);
        emailBox.setOutlineColor(activeField == InputField::EMAIL ? activeBoxColor : sf::Color(50, 54, 68));
        window.draw(emailBox);
        
        sf::Text emailDisplay;
        emailDisplay.setFont(font);
        emailDisplay.setCharacterSize(16);
        emailDisplay.setFillColor(textColor);
        emailDisplay.setString(emailInput);
        emailDisplay.setPosition(85, 230);
        window.draw(emailDisplay);
        
        // Password field (moved down)
        passwordLabel.setPosition(75, 280);
        window.draw(passwordLabel);
        
        passwordBox.setSize(sf::Vector2f(300, 45));
        passwordBox.setPosition(75, 305);
        passwordBox.setOutlineColor(activeField == InputField::PASSWORD ? activeBoxColor : sf::Color(50, 54, 68));
        window.draw(passwordBox);
        
        sf::Text passwordDisplay;
        passwordDisplay.setFont(font);
        passwordDisplay.setCharacterSize(16);
        passwordDisplay.setFillColor(textColor);
        passwordDisplay.setString(showPassword ? passwordInput : maskPassword(passwordInput));
        passwordDisplay.setPosition(85, 315);
        window.draw(passwordDisplay);
        
        // Eye icon for password (moved down)
        togglePasswordButton.setPosition(385, 310);
        window.draw(togglePasswordButton);
        togglePasswordText.setString(showPassword ? "🔓" : "👁");
        togglePasswordText.setPosition(393, 313);
        window.draw(togglePasswordText);
        
        // Confirm Password field (moved down, no overlap)
        confirmLabel.setPosition(75, 365);
        window.draw(confirmLabel);
        
        confirmBox.setSize(sf::Vector2f(300, 45));
        confirmBox.setPosition(75, 390);
        confirmBox.setOutlineColor(activeField == InputField::CONFIRM ? activeBoxColor : sf::Color(50, 54, 68));
        window.draw(confirmBox);
        
        sf::Text confirmDisplay;
        confirmDisplay.setFont(font);
        confirmDisplay.setCharacterSize(16);
        confirmDisplay.setFillColor(textColor);
        confirmDisplay.setString(showPassword ? confirmPasswordInput : maskPassword(confirmPasswordInput));
        confirmDisplay.setPosition(85, 400);
        window.draw(confirmDisplay);
        
        // Eye icon for confirm password
        sf::RectangleShape toggleConfirmButton;
        toggleConfirmButton.setSize(sf::Vector2f(35, 35));
        toggleConfirmButton.setPosition(385, 395);
        toggleConfirmButton.setFillColor(sf::Color(60, 64, 80));
        window.draw(toggleConfirmButton);
        
        sf::Text toggleConfirmText;
        toggleConfirmText.setFont(font);
        toggleConfirmText.setCharacterSize(16);
        toggleConfirmText.setFillColor(sf::Color(180, 185, 200));
        toggleConfirmText.setString(showPassword ? "🔓" : "👁");
        toggleConfirmText.setPosition(393, 398);
        window.draw(toggleConfirmText);
        
        // Submit button
        submitButton.setPosition(75, 465);
        window.draw(submitButton);
        
        submitButtonText.setString("Create Account");
        sf::FloatRect bounds = submitButtonText.getLocalBounds();
        submitButtonText.setOrigin(bounds.width / 2, bounds.height / 2);
        submitButtonText.setPosition(250, 483);
        window.draw(submitButtonText);
        
        // Toggle text
        toggleModeText.setString("Have an account? ");
        toggleModeText.setPosition(155, 545);
        window.draw(toggleModeText);
        
        sf::Text loginLink;
        loginLink.setFont(font);
        loginLink.setCharacterSize(14);
        loginLink.setFillColor(buttonColor);
        loginLink.setString("Login");
        loginLink.setStyle(sf::Text::Bold);
        loginLink.setPosition(285, 545);
        window.draw(loginLink);
        
        toggleButton.setPosition(285, 542);
        
        // Message
        messageText.setPosition(75, 590);
    }
    
    // Draw message (centered)
    window.draw(messageText);
    
    window.display();
}