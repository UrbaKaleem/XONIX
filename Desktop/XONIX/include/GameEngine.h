
#ifndef GAMEENGINE_H
#define GAMEENGINE_H

// Forward declarations
class Leaderboard;
class Matchmaking;
class Inventory;
class Themes;
class GameState;
// Difficulty Constants (instead of enum)
#define DIFFICULTY_EASY 0
#define DIFFICULTY_MEDIUM 1
#define DIFFICULTY_HARD 2

struct DifficultySettings {
    int enemyCount;
    float enemySpeedMultiplier;
    float moveDelay;
    float powerSpawnInterval;
    const char* name;
    
    DifficultySettings() {
        enemyCount = 4;
        enemySpeedMultiplier = 1.0f;
        moveDelay = 0.03f;
        powerSpawnInterval = 20.0f;
        name = "Medium";
    }
    
    static DifficultySettings getSettings(int difficulty) {
        DifficultySettings settings;
        
        if (difficulty == DIFFICULTY_EASY) {
            settings.enemyCount = 2;
            settings.enemySpeedMultiplier = 0.7f;
            settings.moveDelay = 0.04f;
            settings.powerSpawnInterval = 15.0f;
            settings.name = "Easy";
        }
        else if (difficulty == DIFFICULTY_MEDIUM) {
            settings.enemyCount = 4;
            settings.enemySpeedMultiplier = 1.0f;
            settings.moveDelay = 0.03f;
            settings.powerSpawnInterval = 20.0f;
            settings.name = "Medium";
        }
        else if (difficulty == DIFFICULTY_HARD) {
            settings.enemyCount = 6;
            settings.enemySpeedMultiplier = 1.5f;
            settings.moveDelay = 0.025f;
            settings.powerSpawnInterval = 25.0f;
            settings.name = "Hard";
        }
        
        return settings;
    }
};

class GameEngine {
public:
    /**
     * Main game loop function
     * 
     * @param username1 - Player 1 username (single player or multiplayer)
     * @param username2 - Player 2 username (only for multiplayer, can be nullptr)
     * @param enableMultiplayer - true for 2-player mode, false for single player
     * @param lbptr - Pointer to Leaderboard object (for score submission)
     * @param mmptr - Pointer to Matchmaking object (for queue management)
     * @param invptr - Pointer to Inventory object (for powerup management)
     * @param themesTree - Pointer to Themes AVL tree (for theme colors)
     * @param themeID - ID of the theme to apply (0-7 for default themes)
     * 
     * @return Game result code:
     *         100 = Play again
     *         -99 = Return to main menu
     *         -1 = Quit game
     *         positive value = final score (if window closed normally)
     */
    int runGame(const char* username1, 
                const char* username2, 
                bool enableMultiplayer,
                Leaderboard* lbptr, 
                Matchmaking* mmptr, 
                Inventory* invptr,
                Themes* themesTree,
                int themeID,
                int difficulty = DIFFICULTY_MEDIUM);  // <-- int!
    
    int runGameFromSave(GameState& savedState,
                       Leaderboard* lbptr, 
                       Matchmaking* mmptr, 
                       Inventory* invptr,
                       Themes* themesTree,
                       int themeID);
};


#endif
