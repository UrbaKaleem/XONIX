#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Friendsystem.h"

using namespace std;

// Match History Node
struct MatchRecord {
    char opponent[64];
    int playerScore;
    int opponentScore;
    bool won;
    time_t timestamp;
    char gameMode[20];
    
    MatchRecord() {
        opponent[0] = '\0';
        playerScore = 0;
        opponentScore = 0;
        won = false;
        timestamp = 0;
        gameMode[0] = '\0';
    }
};

struct MatchNode {
    MatchRecord record;
    MatchNode* next;
    
    MatchNode(const MatchRecord& rec) : record(rec), next(nullptr) {}
};

class Player {
private:
    int id;
    string username;
    string email;
    string password;
    int totalScore;
    int powerUpInventory;
    int themeID;
    FriendNode* friends;
    
    // Match History
    MatchNode* matchHistory;
    int totalWins;
    int totalLosses;
    int totalMatches;

public:
    Player();
    ~Player();
    
    // Authentication
    bool checkAccount();
    bool registerPlayer();
    bool loginPlayer();
    bool forgotPassword();
    string generateOTP();
    bool verifyOTP();
     bool isPasswordStrong(const string &pass);
    
    // File operations
    void loadFromFile();
    void saveToFile();
    
    // Friends
    void loadFriendsFromFile();
    void saveFriendsToFile();
    bool addFriend(const string& friendName);
    void showFriends();
    
    // Match History
    void addMatchResult(const char* opponent, int myScore, int oppScore, bool isMultiplayer);
    void loadMatchHistory();
    void saveMatchHistory();
    void showMatchHistory();
    void clearMatchHistory();
    
    // Profile Display
    void showProfile();
    
    // Getters - DECLARATIONS ONLY (implementations in .cpp)
    int getID() const;
    string getUsername() const;
    int getScore() const;
    int getInventory() const;
    int getThemeID() const;
    int getTotalWins() const;      // Just declaration
    int getTotalLosses() const;    // Just declaration
    int getTotalMatches() const;   // Just declaration
    
    // Setters
    void setScore(int s);
    void setInventory(int c);
    void setThemeID(int t);
};

#endif // PLAYER_H