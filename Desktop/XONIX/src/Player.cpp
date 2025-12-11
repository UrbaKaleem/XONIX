#include "../include/Player.h"
#include "../include/loginscreen.h"  // For PasswordHasher
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <random>
#include <sstream>
#include <iomanip>
#include <cstring>

using namespace std;

// -----------------------------
// Constructor & Destructor
// -----------------------------
Player::Player()
{
    id = 0;
    username = "";
    email = "";
    password = "";
    totalScore = 0;
    powerUpInventory = 0;
    themeID = 0;
    friends = nullptr;
    matchHistory = nullptr;
    totalWins = 0;
    totalLosses = 0;
    totalMatches = 0;
}

Player::~Player()
{
    // Clean up match history linked list
    clearMatchHistory();
}

void Player::clearMatchHistory()
{
    MatchNode* current = matchHistory;
    while (current)
    {
        MatchNode* temp = current;
        current = current->next;
        delete temp;
    }
    matchHistory = nullptr;
}

// -----------------------------
// Load Player Data from File
// -----------------------------
void Player::loadFromFile()
{
    ifstream in("data/users.txt");
    string line;

    while (getline(in, line))
    {
        if (line.empty())
            continue;

        size_t p1 = line.find(",");
        size_t p2 = line.find(",", p1 + 1);
        size_t p3 = line.find(",", p2 + 1);
        size_t p4 = line.find(",", p3 + 1);
        size_t p5 = line.find(",", p4 + 1);
        size_t p6 = line.find(",", p5 + 1);
        size_t p7 = line.find(",", p6 + 1);
        size_t p8 = line.find(",", p7 + 1);

        string u = line.substr(p1 + 1, p2 - p1 - 1);
        if (u == username)
        {
            id = stoi(line.substr(0, p1));
            email = line.substr(p2 + 1, p3 - p2 - 1);
            password = line.substr(p3 + 1, p4 - p3 - 1);  // This is a hash
            totalScore = stoi(line.substr(p4 + 1, p5 - p4 - 1));
            powerUpInventory = (p6 != string::npos ? stoi(line.substr(p5 + 1, p6 - p5 - 1)) : stoi(line.substr(p5 + 1)));
            themeID = (p6 != string::npos ? stoi(line.substr(p6 + 1, (p7 != string::npos ? p7 - p6 - 1 : string::npos))) : 0);

            // Load wins/losses if they exist
            if (p7 != string::npos)
            {
                totalWins = stoi(line.substr(p7 + 1, (p8 != string::npos ? p8 - p7 - 1 : string::npos)));
            }
            if (p8 != string::npos)
            {
                totalLosses = stoi(line.substr(p8 + 1));
            }
            totalMatches = totalWins + totalLosses;

            loadFriendsFromFile();
            loadMatchHistory();
            break;
        }
    }
    in.close();
}

// -----------------------------
// Save Player Data to File
// -----------------------------
void Player::saveToFile()
{
    ifstream in("data/users.txt");
    ofstream out("data/temp.txt");

    string line;
    while (getline(in, line))
    {
        if (line.empty())
            continue;

        size_t p1 = line.find(",");
        size_t p2 = line.find(",", p1 + 1);
        string u = line.substr(p1 + 1, p2 - p1 - 1);

        if (u == username)
        {
            out << id << "," << username << "," << email << "," << password
                << "," << totalScore << "," << powerUpInventory << "," << themeID
                << "," << totalWins << "," << totalLosses << "\n";
        }
        else
        {
            out << line << "\n";
        }
    }

    in.close();
    out.close();
    remove("data/users.txt");
    rename("data/temp.txt", "data/users.txt");

    saveFriendsToFile();
    saveMatchHistory();
}

// -----------------------------
// OTP Generation & Verification (IMPROVED)
// -----------------------------
string Player::generateOTP()
{
    // Use proper random number generation
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1000, 9999);
    
    int otpNum = dis(gen);
    return to_string(otpNum);
}

bool Player::verifyOTP()
{
    string sentOTP = generateOTP();
    
    cout << "\n╔════════════════════════════════════════╗" << endl;
    cout << "║     EMAIL VERIFICATION REQUIRED        ║" << endl;
    cout << "╚════════════════════════════════════════╝" << endl;
    cout << "\n📧 A verification code has been sent to: " << email << endl;
    cout << "\n⚠️  DEMO MODE: Your OTP is: " << sentOTP << endl;
    cout << "   (In production, this would be sent via email)\n" << endl;

    string entered;
    int attempts = 3;
    
    while (attempts > 0) {
        cout << "Enter 4-digit OTP: ";
        cin >> entered;
        
        if (entered == sentOTP) {
            cout << "✓ Verification successful!\n" << endl;
            return true;
        }
        
        attempts--;
        if (attempts > 0) {
            cout << "✗ Incorrect OTP. " << attempts << " attempts remaining.\n" << endl;
        }
    }
    
    cout << "✗ Verification failed. Too many incorrect attempts.\n" << endl;
    return false;
}

// -----------------------------
// Check Account (Deprecated - Use GUI)
// -----------------------------
bool Player::checkAccount()
{
    cout << "\n⚠️  This text-based login is deprecated." << endl;
    cout << "Please use the GUI login screen for secure authentication.\n" << endl;
    
    string ans;
    cout << "\nDo you have an account? (yes/no): ";
    cin >> ans;

    if (ans == "no" || ans == "NO" || ans == "No")
    {
        if (registerPlayer())
            return true;
        return false;
    }

    return loginPlayer();
}

// -----------------------------
// Registration (Console - WITH PASSWORD HASHING)
// -----------------------------
bool Player::registerPlayer()
{
    cout << "\n╔════════════════════════════════════════╗" << endl;
    cout << "║       CREATE NEW ACCOUNT               ║" << endl;
    cout << "╚════════════════════════════════════════╝" << endl;
    
    cout << "\nEnter Username: ";
    cin >> username;

    // Check if username exists
    ifstream fin("data/users.txt");
    string line;
    while (getline(fin, line))
    {
        if (line.empty()) continue;
        
        size_t p1 = line.find(",");
        size_t p2 = line.find(",", p1 + 1);
        if (p1 != string::npos && p2 != string::npos) {
            string existingUser = line.substr(p1 + 1, p2 - p1 - 1);
            if (existingUser == username) {
                cout << "✗ Username already exists! Try another.\n";
                fin.close();
                return false;
            }
        }
    }
    fin.close();

    cout << "Enter Email: ";
    cin >> email;
    
    // Validate email format
    if (email.find('@') == string::npos || email.find('.') == string::npos) {
        cout << "✗ Invalid email format!\n";
        return false;
    }

    cout << "\n📋 Password Requirements:" << endl;
    cout << "   • At least 8 characters" << endl;
    cout << "   • At least 1 uppercase letter" << endl;
    cout << "   • At least 1 lowercase letter" << endl;
    cout << "   • At least 1 digit" << endl;
    cout << "   • At least 1 special character (!@#$%^&*)\n" << endl;

    cout << "Enter Password: ";
    cin >> password;

    // Strong password check
    if (!isPasswordStrong(password))
    {
        cout << "\n✗ Password does not meet security requirements!\n";
        return false;
    }

    cout << "Confirm Password: ";
    string confirm;
    cin >> confirm;
    
    if (confirm != password)
    {
        cout << "\n✗ Passwords do not match!\n";
        return false;
    }

    // OTP verification
    if (!verifyOTP())
    {
        cout << "✗ Registration failed due to verification failure.\n";
        return false;
    }

    // Hash the password before saving
    string hashedPassword = PasswordHasher::hashPassword(password);
    password = hashedPassword;  // Store hash instead of plain text

    // Assign unique ID
    id = 1;
    ifstream in("data/users.txt");
    while (getline(in, line))
    {
        if (line.empty())
            continue;
        int commaPos = line.find(",");
        if (commaPos != string::npos)
        {
            string idStr = line.substr(0, commaPos);
            if (!idStr.empty() && isdigit(idStr[0]))
            {
                try
                {
                    int lastID = stoi(idStr);
                    if (lastID >= id)
                        id = lastID + 1;
                }
                catch (...) { }
            }
        }
    }
    in.close();

    totalScore = 0;
    powerUpInventory = 0;
    themeID = 0;
    totalWins = 0;
    totalLosses = 0;
    totalMatches = 0;

    // Save to file with hashed password
    ofstream out("data/users.txt", ios::app);
    out << id << "," << username << "," << email << "," << password
        << "," << totalScore << "," << powerUpInventory << "," << themeID
        << "," << totalWins << "," << totalLosses << "\n";
    out.close();

    cout << "\n✓ Account created successfully!" << endl;
    cout << "   Your ID: " << id << endl;
    return true;
}

// -----------------------------
// Login (Console - Use hashed passwords)
// -----------------------------
bool Player::loginPlayer()
{
    cout << "\n╔════════════════════════════════════════╗" << endl;
    cout << "║             LOGIN                      ║" << endl;
    cout << "╚════════════════════════════════════════╝" << endl;
    
    cout << "\nEnter username: ";
    cin >> username;

    string inputPass;
    int attempts = 3;
    bool found = false;
    string storedHash;

    // Find user and get stored password hash
    ifstream file("data/users.txt");
    string line;
    while (getline(file, line))
    {
        if (line.empty())
            continue;

        size_t p1 = line.find(",");
        size_t p2 = line.find(",", p1 + 1);
        size_t p3 = line.find(",", p2 + 1);
        size_t p4 = line.find(",", p3 + 1);
        size_t p5 = line.find(",", p4 + 1);
        size_t p6 = line.find(",", p5 + 1);
        size_t p7 = line.find(",", p6 + 1);
        size_t p8 = line.find(",", p7 + 1);

        if (p1 == string::npos || p2 == string::npos || p3 == string::npos || p4 == string::npos)
            continue;

        string u = line.substr(p1 + 1, p2 - p1 - 1);
        if (u == username)
        {
            try {
                id = stoi(line.substr(0, p1));
            } catch (...) {
                id = 0;
            }
            
            email = line.substr(p2 + 1, p3 - p2 - 1);
            storedHash = line.substr(p3 + 1, p4 - p3 - 1);
            password = storedHash;  // Store the hash
            
            try {
                totalScore = stoi(line.substr(p4 + 1, p5 - p4 - 1));
            } catch (...) {
                totalScore = 0;
            }
            
            try {
                powerUpInventory = (p5 != string::npos ? 
                    stoi(line.substr(p5 + 1, (p6 != string::npos ? p6 - p5 - 1 : string::npos))) : 0);
            } catch (...) {
                powerUpInventory = 0;
            }
            
            try {
                themeID = (p6 != string::npos ? stoi(line.substr(p6 + 1, (p7 != string::npos ? p7 - p6 - 1 : string::npos))) : 0);
            } catch (...) {
                themeID = 0;
            }

            // Load wins/losses if they exist
            try {
                if (p7 != string::npos) {
                    totalWins = stoi(line.substr(p7 + 1, (p8 != string::npos ? p8 - p7 - 1 : string::npos)));
                }
            } catch (...) {
                totalWins = 0;
            }
            
            try {
                if (p8 != string::npos) {
                    totalLosses = stoi(line.substr(p8 + 1));
                }
            } catch (...) {
                totalLosses = 0;
            }
            
            totalMatches = totalWins + totalLosses;

            found = true;
            break;
        }
    }
    file.close();

    if (!found)
    {
        cout << "✗ No account found with username: " << username << endl;
        return false;
    }

    // Verify password with stored hash
    while (attempts > 0) {
        cout << "\nEnter password: ";
        cin >> inputPass;

        if (PasswordHasher::verifyPassword(inputPass, storedHash))
        {
            cout << "\n✓ Login successful! Welcome back, " << username << "!\n";
            loadFriendsFromFile();
            loadMatchHistory();
            return true;
        }

        attempts--;
        if (attempts > 0) {
            cout << "✗ Incorrect password! " << attempts << " attempts remaining." << endl;
        }
    }

    cout << "\n✗ Too many failed login attempts.\n";
    cout << "\nForgot password? (yes/no): ";
    string ans;
    cin >> ans;
    
    if (ans == "yes" || ans == "YES")
        return forgotPassword();
        
    return false;
}

// -----------------------------
// Forgot Password (WITH PASSWORD HASHING)
// -----------------------------
bool Player::forgotPassword()
{
    cout << "\n╔════════════════════════════════════════╗" << endl;
    cout << "║         PASSWORD RESET                 ║" << endl;
    cout << "╚════════════════════════════════════════╝" << endl;
    
    cout << "\nResetting password for: " << username << endl;
    cout << "Email on file: " << email << endl;

    if (!verifyOTP())
    {
        cout << "✗ Cannot reset password - verification failed.\n";
        return false;
    }

    cout << "\nEnter new password: ";
    string newPass;
    cin >> newPass;
    
    if (!isPasswordStrong(newPass)) {
        cout << "✗ New password does not meet security requirements!\n";
        return false;
    }
    
    cout << "Confirm new password: ";
    string confirm;
    cin >> confirm;
    
    if (confirm != newPass)
    {
        cout << "✗ Passwords do not match.\n";
        return false;
    }

    // Hash the new password
    string hashedPassword = PasswordHasher::hashPassword(newPass);
    password = hashedPassword;

    // Update file with new hashed password
    ifstream in("data/users.txt");
    ofstream out("data/temp.txt");
    string line;
    
    while (getline(in, line))
    {
        if (line.empty())
            continue;

        size_t p1 = line.find(",");
        size_t p2 = line.find(",", p1 + 1);
        
        if (p1 != string::npos && p2 != string::npos) {
            string fileUser = line.substr(p1 + 1, p2 - p1 - 1);
            
            if (fileUser == username)
            {
                out << id << "," << username << "," << email << "," << password
                    << "," << totalScore << "," << powerUpInventory << "," << themeID
                    << "," << totalWins << "," << totalLosses << "\n";
            }
            else
            {
                out << line << "\n";
            }
        }
    }
    
    in.close();
    out.close();
    remove("data/users.txt");
    rename("data/temp.txt", "data/users.txt");

    cout << "\n✓ Password reset successful!\n";
    return true;
}

// -----------------------------
// Password Strength Validation
// -----------------------------
bool Player::isPasswordStrong(const string &pass)
{
    if (pass.length() < 8)
        return false;

    bool hasUpper = false, hasLower = false, hasDigit = false, hasSymbol = false;

    for (char c : pass)
    {
        if (isupper(c))
            hasUpper = true;
        else if (islower(c))
            hasLower = true;
        else if (isdigit(c))
            hasDigit = true;
        else
            hasSymbol = true;
    }

    return hasUpper && hasLower && hasDigit && hasSymbol;
}

// -----------------------------
// Match History (NEW FEATURE)
// -----------------------------
void Player::addMatchResult(const char* opponent, int myScore, int oppScore, bool isMultiplayer)
{
    MatchRecord record;
    strncpy(record.opponent, opponent, 63);
    record.opponent[63] = '\0';
    record.playerScore = myScore;
    record.opponentScore = oppScore;
    record.won = (myScore > oppScore);
    record.timestamp = time(0);
    strncpy(record.gameMode, isMultiplayer ? "Multiplayer" : "Single", 19);
    record.gameMode[19] = '\0';
    
    // Add to linked list (at front)
    MatchNode* newNode = new MatchNode(record);
    newNode->next = matchHistory;
    matchHistory = newNode;
    
    // Update stats
    totalMatches++;
    if (record.won) totalWins++;
    else totalLosses++;
    
    // Save to file
    saveMatchHistory();
}

void Player::loadMatchHistory()
{
    clearMatchHistory();
    totalWins = 0;
    totalLosses = 0;
    totalMatches = 0;
    
    ifstream in("data/match_history.txt");
    if (!in) return;
    
    string line;
    while (getline(in, line))
    {
        if (line.rfind(username + ",", 0) != 0) continue;
        
        size_t p1 = line.find(",");
        size_t p2 = line.find(",", p1 + 1);
        size_t p3 = line.find(",", p2 + 1);
        size_t p4 = line.find(",", p3 + 1);
        size_t p5 = line.find(",", p4 + 1);
        size_t p6 = line.find(",", p5 + 1);
        
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos ||
            p4 == string::npos || p5 == string::npos || p6 == string::npos) continue;
        
        MatchRecord record;
        string opp = line.substr(p1 + 1, p2 - p1 - 1);
        strncpy(record.opponent, opp.c_str(), 63);
        record.opponent[63] = '\0';
        
        try {
            record.playerScore = stoi(line.substr(p2 + 1, p3 - p2 - 1));
            record.opponentScore = stoi(line.substr(p3 + 1, p4 - p3 - 1));
            record.won = (line.substr(p4 + 1, p5 - p4 - 1) == "1");
            record.timestamp = (time_t)stol(line.substr(p5 + 1, p6 - p5 - 1));
            
            string mode = line.substr(p6 + 1);
            strncpy(record.gameMode, mode.c_str(), 19);
            record.gameMode[19] = '\0';
            
            MatchNode* newNode = new MatchNode(record);
            newNode->next = matchHistory;
            matchHistory = newNode;
            
            totalMatches++;
            if (record.won) totalWins++;
            else totalLosses++;
        } catch (...) {
            continue;
        }
    }
    in.close();
}

void Player::saveMatchHistory()
{
    ifstream in("data/match_history.txt");
    ofstream out("data/temp_history.txt");
    
    string line;
    if (in) {
        while (getline(in, line)) {
            if (line.rfind(username + ",", 0) == 0) continue;
            out << line << "\n";
        }
        in.close();
    }
    
    MatchNode* current = matchHistory;
    while (current) {
        out << username << ","
            << current->record.opponent << ","
            << current->record.playerScore << ","
            << current->record.opponentScore << ","
            << (current->record.won ? "1" : "0") << ","
            << current->record.timestamp << ","
            << current->record.gameMode << "\n";
        current = current->next;
    }
    
    out.close();
    remove("data/match_history.txt");
    rename("data/temp_history.txt", "data/match_history.txt");
}

void Player::showMatchHistory()
{
    cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    cout << "║                     MATCH HISTORY                              ║\n";
    cout << "╠════════════════════════════════════════════════════════════════╣\n";
    
    if (!matchHistory) {
        cout << "║                    No matches played yet                       ║\n";
        cout << "╚════════════════════════════════════════════════════════════════╝\n";
        return;
    }
    
    cout << "║  Date/Time     │  Opponent      │  Score     │  Result  │ Mode ║\n";
    cout << "╠════════════════════════════════════════════════════════════════╣\n";
    
    MatchNode* current = matchHistory;
    int count = 0;
    while (current && count < 10) {
        struct tm* timeinfo = localtime(&current->record.timestamp);
        char timeStr[20];
        strftime(timeStr, 20, "%m/%d %H:%M", timeinfo);
        
        char scoreStr[15];
        sprintf(scoreStr, "%d - %d", current->record.playerScore, current->record.opponentScore);
        
        const char* result = current->record.won ? "WIN " : "LOSS";
        const char* mode = current->record.gameMode;
        
        printf("║  %-13s │  %-13s │  %-9s │  %-6s │ %-4s ║\n",
               timeStr, current->record.opponent, scoreStr, result, mode);
        
        current = current->next;
        count++;
    }
    
    cout << "╚════════════════════════════════════════════════════════════════╝\n";
}

// -----------------------------
// Profile Display (NEW FEATURE)
// -----------------------------
void Player::showProfile()
{
    cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    cout << "║                        PLAYER PROFILE                          ║\n";
    cout << "╠════════════════════════════════════════════════════════════════╣\n";
    cout << "║                                                                ║\n";
    
    printf("║  Username:        %-44s ║\n", username.c_str());
    printf("║  Player ID:       %-44d ║\n", id);
    printf("║  Total Score:     %-44d ║\n", totalScore);
    printf("║  Power-Ups:       %-44d ║\n", powerUpInventory);
    
    cout << "║                                                                ║\n";
    cout << "╠════════════════════════════════════════════════════════════════╣\n";
    cout << "║                      MATCH STATISTICS                          ║\n";
    cout << "╠════════════════════════════════════════════════════════════════╣\n";
    
    printf("║  Total Matches:   %-44d ║\n", totalMatches);
    printf("║  Wins:            %-44d ║\n", totalWins);
    printf("║  Losses:          %-44d ║\n", totalLosses);
    
    if (totalMatches > 0) {
        float winRate = (float)totalWins / totalMatches * 100.0f;
        printf("║  Win Rate:        %.1f%%                                        ║\n", winRate);
    } else {
        cout << "║  Win Rate:        N/A                                          ║\n";
    }
    
    cout << "║                                                                ║\n";
    cout << "╠════════════════════════════════════════════════════════════════╣\n";
    cout << "║                         FRIENDS                                ║\n";
    cout << "╠════════════════════════════════════════════════════════════════╣\n";
    
    if (!friends) {
        cout << "║                      No friends added yet                      ║\n";
    } else {
        FriendNode* current = friends;
        int friendCount = 0;
        while (current) {
            printf("║  • %-60s ║\n", current->name.c_str());
            current = current->next;
            friendCount++;
            if (friendCount >= 5) break;
        }
        if (friendCount >= 5 && friends) {
            cout << "║    ... and more                                                ║\n";
        }
    }
    
    cout << "╚════════════════════════════════════════════════════════════════╝\n";
    
    showMatchHistory();
}

// -----------------------------
// Friends System
// -----------------------------
void Player::loadFriendsFromFile()
{
    FriendSystem fs;
    fs.loadFriends(username, friends);
}

void Player::saveFriendsToFile()
{
    FriendSystem fs;
    fs.saveFriends(username, friends);
}

bool Player::addFriend(const string &friendName)
{
    FriendSystem fs;
    bool success = fs.addFriend(username, friendName);
    if (success)
        loadFriendsFromFile();
    return success;
}

void Player::showFriends()
{
    FriendSystem fs;
    fs.showFriends(username);
}

// -----------------------------
// Getters & Setters
// -----------------------------
int Player::getInventory() const { return powerUpInventory; }
void Player::setInventory(int c) { powerUpInventory = c; }

int Player::getID() const { return id; }
string Player::getUsername() const { return username; }
int Player::getScore() const { return totalScore; }
void Player::setScore(int s) { totalScore = s; }
int Player::getThemeID() const { return themeID; }
void Player::setThemeID(int t) { themeID = t; }

// New getters for match statistics
int Player::getTotalWins() const { return totalWins; }
int Player::getTotalLosses() const { return totalLosses; }
int Player::getTotalMatches() const { return totalMatches; }