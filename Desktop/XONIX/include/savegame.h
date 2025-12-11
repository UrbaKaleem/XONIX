#ifndef SAVEGAME_H
#define SAVEGAME_H

#include <string>
#include <ctime>
#include <fstream>
#include <iostream>
#include <cstring>

using namespace std;

// Constants matching GameEngine
const int SAVE_M = 25;
const int SAVE_N = 40;
const int MAX_SAVE_ENEMIES = 8;
const int MAX_SAVE_POWERS = 12;

// Enemy data for save
struct SavedEnemy {
    float xf, yf;
    float vx, vy;
    int frozen;
    
    SavedEnemy() : xf(0), yf(0), vx(0), vy(0), frozen(0) {}
};

// Power-up data for save
struct SavedPower {
    int gy, gx;
    int type;
    int active;
    
    SavedPower() : gy(-1), gx(-1), type(0), active(0) {}
};

// Player data for save
struct SavedPlayer {
    int gx, gy;
    int dx, dy;
    int score;
    int trailCount;
    int powerInv;
    int shield;
    float shieldUntil;
    int alive;
    char username[64];
    
    SavedPlayer() {
        gx = gy = dx = dy = 0;
        score = trailCount = powerInv = shield = 0;
        shieldUntil = 0.0f;
        alive = 1;
        username[0] = '\0';
    }
};

// Complete game state
struct GameState {
    // Save metadata
    char saveID[32];
    char playerName[64];
    time_t timestamp;
    bool isMultiplayer;
    
    // Grid data
    int grid[SAVE_M][SAVE_N];
    int ownerGrid[SAVE_M][SAVE_N];
    
    // Players
    SavedPlayer players[2];
    
    // Enemies
    SavedEnemy enemies[MAX_SAVE_ENEMIES];
    int enemyCount;
    int enemiesFrozen;
    float enemiesFrozenUntil;
    
    // Power-ups on map
    SavedPower powerMap[MAX_SAVE_POWERS];
    float lastPowerSpawn;
    
    // Player frozen states
    int playerFrozen[2];
    float playerFrozenUntil[2];
    
    // Reward counters
    int rewardCounter[2];
    int captureThreshold[2];
    int highestPowerAward[2];
    
    // Game time
    float gameTime;
    
    GameState() {
        saveID[0] = '\0';
        playerName[0] = '\0';
        timestamp = 0;
        isMultiplayer = false;
        
        for (int i = 0; i < SAVE_M; i++)
            for (int j = 0; j < SAVE_N; j++) {
                grid[i][j] = 0;
                ownerGrid[i][j] = 0;
            }
        
        enemyCount = 0;
        enemiesFrozen = 0;
        enemiesFrozenUntil = 0.0f;
        lastPowerSpawn = 0.0f;
        
        playerFrozen[0] = playerFrozen[1] = 0;
        playerFrozenUntil[0] = playerFrozenUntil[1] = 0.0f;
        
        rewardCounter[0] = rewardCounter[1] = 0;
        captureThreshold[0] = captureThreshold[1] = 10;
        highestPowerAward[0] = highestPowerAward[1] = 0;
        
        gameTime = 0.0f;
    }
};

// Save Game Manager Class
class SaveGameManager {
private:
    static const int MAX_SAVES = 20;
    
    struct SaveInfo {
        char saveID[32];
        char playerName[64];
        time_t timestamp;
        int score;
        bool isMultiplayer;
        bool exists;
        
        SaveInfo() {
            saveID[0] = '\0';
            playerName[0] = '\0';
            timestamp = 0;
            score = 0;
            isMultiplayer = false;
            exists = false;
        }
    };
    
    SaveInfo saves[MAX_SAVES];
    int saveCount;
    
public:
    SaveGameManager() : saveCount(0) {
        loadSaveIndex();
    }
    
    // Generate unique save ID
    string generateSaveID(const char* username) {
        time_t now = time(0);
        char buffer[32];
        snprintf(buffer, 32, "%s_%ld", username, (long)now);
        return string(buffer);
    }
    
    // Save game to file
    bool saveGame(const GameState& state) {
        string filename = "data/saves/" + string(state.saveID) + ".sav";
        
        ofstream out(filename.c_str(), ios::binary);
        if (!out) {
            cerr << "Error: Could not create save file!" << endl;
            return false;
        }
        
        // Write entire game state as binary
        out.write((char*)&state, sizeof(GameState));
        out.close();
        
        // Update index
        addToIndex(state);
        saveSaveIndex();
        
        cout << "✓ Game saved: " << state.saveID << endl;
        return true;
    }
    
    // Load game from file
    bool loadGame(const char* saveID, GameState& state) {
        string filename = "data/saves/" + string(saveID) + ".sav";
        
        ifstream in(filename.c_str(), ios::binary);
        if (!in) {
            cerr << "Error: Save file not found!" << endl;
            return false;
        }
        
        // Read entire game state
        in.read((char*)&state, sizeof(GameState));
        in.close();
        
        cout << "✓ Game loaded: " << saveID << endl;
        return true;
    }
    
    // Delete save file
    bool deleteSave(const char* saveID) {
        string filename = "data/saves/" + string(saveID) + ".sav";
        
        if (remove(filename.c_str()) == 0) {
            removeFromIndex(saveID);
            saveSaveIndex();
            cout << "✓ Save deleted: " << saveID << endl;
            return true;
        }
        
        cerr << "Error: Could not delete save file!" << endl;
        return false;
    }
    
    // Get list of saves
    int getSaveCount() const { return saveCount; }
    
    const SaveInfo& getSaveInfo(int index) const {
        static SaveInfo empty;
        if (index < 0 || index >= saveCount) return empty;
        return saves[index];
    }
    
    // Load save index from file
    void loadSaveIndex() {
        saveCount = 0;
        
        ifstream in("data/saves/index.txt");
        if (!in) return;
        
        string line;
        while (getline(in, line) && saveCount < MAX_SAVES) {
            if (line.empty()) continue;
            
            // Parse: saveID,playerName,timestamp,score,isMultiplayer
            size_t p1 = line.find(',');
            size_t p2 = line.find(',', p1 + 1);
            size_t p3 = line.find(',', p2 + 1);
            size_t p4 = line.find(',', p3 + 1);
            
            if (p1 == string::npos || p2 == string::npos || 
                p3 == string::npos || p4 == string::npos) continue;
            
            string sid = line.substr(0, p1);
            string pname = line.substr(p1 + 1, p2 - p1 - 1);
            string tstr = line.substr(p2 + 1, p3 - p2 - 1);
            string sstr = line.substr(p3 + 1, p4 - p3 - 1);
            string mstr = line.substr(p4 + 1);
            
            strncpy(saves[saveCount].saveID, sid.c_str(), 31);
            saves[saveCount].saveID[31] = '\0';
            
            strncpy(saves[saveCount].playerName, pname.c_str(), 63);
            saves[saveCount].playerName[63] = '\0';
            
            saves[saveCount].timestamp = (time_t)atol(tstr.c_str());
            saves[saveCount].score = atoi(sstr.c_str());
            saves[saveCount].isMultiplayer = (mstr == "1");
            saves[saveCount].exists = true;
            
            saveCount++;
        }
        
        in.close();
    }
    
    // Save index to file
    void saveSaveIndex() {
        ofstream out("data/saves/index.txt");
        if (!out) return;
        
        for (int i = 0; i < saveCount; i++) {
            if (!saves[i].exists) continue;
            
            out << saves[i].saveID << ","
                << saves[i].playerName << ","
                << saves[i].timestamp << ","
                << saves[i].score << ","
                << (saves[i].isMultiplayer ? "1" : "0") << "\n";
        }
        
        out.close();
    }
    
    // Add save to index
    void addToIndex(const GameState& state) {
        // Check if already exists
        for (int i = 0; i < saveCount; i++) {
            if (strcmp(saves[i].saveID, state.saveID) == 0) {
                // Update existing
                saves[i].timestamp = state.timestamp;
                saves[i].score = state.players[0].score;
                saves[i].isMultiplayer = state.isMultiplayer;
                return;
            }
        }
        
        // Add new
        if (saveCount < MAX_SAVES) {
            strncpy(saves[saveCount].saveID, state.saveID, 31);
            saves[saveCount].saveID[31] = '\0';
            
            strncpy(saves[saveCount].playerName, state.playerName, 63);
            saves[saveCount].playerName[63] = '\0';
            
            saves[saveCount].timestamp = state.timestamp;
            saves[saveCount].score = state.players[0].score;
            saves[saveCount].isMultiplayer = state.isMultiplayer;
            saves[saveCount].exists = true;
            
            saveCount++;
        }
    }
    
    // Remove save from index
    void removeFromIndex(const char* saveID) {
        for (int i = 0; i < saveCount; i++) {
            if (strcmp(saves[i].saveID, saveID) == 0) {
                // Shift remaining saves
                for (int j = i; j < saveCount - 1; j++) {
                    saves[j] = saves[j + 1];
                }
                saveCount--;
                return;
            }
        }
    }
std::string getLastSaveForUser(const std::string& username) {
    std::ifstream in("data/saves/index.txt");
    if (!in) return "";

    std::string line;
    time_t newest = 0;
    std::string bestID = "";

    while (std::getline(in, line)) {
        if (line.empty()) continue;

        // split by commas
        size_t p1 = line.find(',');
        size_t p2 = line.find(',', p1 + 1);
        size_t p3 = line.find(',', p2 + 1);

        if (p1 == std::string::npos || p2 == std::string::npos || p3 == std::string::npos)
            continue;

        std::string sid = line.substr(0, p1);
        std::string user = line.substr(p1 + 1, p2 - p1 - 1);
        time_t ts = std::stoll(line.substr(p2 + 1, p3 - p2 - 1));

        if (user == username && ts > newest) {
            newest = ts;
            bestID = sid;
        }
    }

    return bestID;  // may be "" if not found
}



    // Display saves list
    void displaySaves() const {
        if (saveCount == 0) {
            cout << "\nNo saved games found.\n";
            return;
        }
        
        cout << "\n╔════════════════════════════════════════════════════════════╗\n";
        cout << "║                    SAVED GAMES                             ║\n";
        cout << "╠════════════════════════════════════════════════════════════╣\n";
        cout << "║  #  │  Player      │  Score  │  Date/Time      │  Mode    ║\n";
        cout << "╠════════════════════════════════════════════════════════════╣\n";
        
        for (int i = 0; i < saveCount; i++) {
            if (!saves[i].exists) continue;
            
            // Format timestamp
            char timeStr[20];
            struct tm* timeinfo = localtime(&saves[i].timestamp);
            strftime(timeStr, 20, "%m/%d %H:%M", timeinfo);
            
            printf("║  %-2d │  %-11s │  %-6d │  %-14s │  %-6s  ║\n",
                   i + 1,
                   saves[i].playerName,
                   saves[i].score,
                   timeStr,
                   saves[i].isMultiplayer ? "Multi" : "Single");
        }
        
        cout << "╚════════════════════════════════════════════════════════════╝\n";
    }
    
    // Get save ID by index (for loading)
    const char* getSaveIDByIndex(int index) const {
        if (index < 0 || index >= saveCount) return nullptr;
        return saves[index].saveID;
    }
};

#endif // SAVEGAME_H