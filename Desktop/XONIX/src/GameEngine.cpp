// GameEngine.cpp
#include "../include/GameEngine.h"
#include "../include/leaderboard.h"
#include "../include/Matchmaking.h"
#include "../include/Inventory.h"
#include "../include/Themes.h"
#include "../include/ThemeNode.h"
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include "../include/Themes.h"      // <- needed for ThemeColors and ThemeNode->colors
#include "../include/ThemeNode.h" 
#include "../include/savegame.h"


#include <ctime>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <fstream>
#include <iostream>

using namespace sf;



// ------------------- NO enums, NO vectors -------------------
#define PT_NONE 0
#define PT_FREEZE 1
#define PT_SHIELD 2

const int M = 25;
const int N = 40;
const int TS = 18;

static int grid[M][N];      // 0 empty, 1 filled, 2 trail, -1 temp (enemy reachable mark)
static int ownerGrid[M][N]; // 0 none, 1 player1, 2 player2 -- tracks owner of trail tiles

const int MAX_ENEMIES = 8;
const int ENEMY_COUNT = 4;
const int MAX_POWER_ON_MAP = 12;
const float POWER_SPAWN_INTERVAL = 20.0f;
const float POWER_FREEZE_DURATION = 3.0f;
const float SHIELD_DURATION = 8.0f;

// Add this function to GameEngine.cpp - Enhanced End Menu with High Score Animation

static int showEndGameMenu(RenderWindow& window, Font& font, 
                          int finalScoreP1, int finalScoreP2,
                          const char* username1, const char* username2,
                          bool enableMultiplayer,
                          Leaderboard* lbptr,
                          int previousBestScore) {
    
    // Check if new high score
    bool isNewHighScore = false;
    bool isInTop10 = false;
    
    if (lbptr) {
        isInTop10 = lbptr->isInLeaderboard(string(username1));
        if (finalScoreP1 > previousBestScore && previousBestScore > 0) {
            isNewHighScore = true;
        }
        // Check if score made it into top 10 for first time
        if (isInTop10 && previousBestScore == 0) {
            isNewHighScore = true;
        }
    }
    
    // Overlay
    RectangleShape overlay(Vector2f(window.getSize().x, window.getSize().y));
    overlay.setFillColor(Color(0, 0, 0, 180));
    
    // Panel - make bigger if high score
    float panelHeight = isNewHighScore ? 400 : 300;
    RectangleShape panel(Vector2f(500, panelHeight));
    panel.setFillColor(Color(30, 30, 40));
    panel.setOutlineThickness(3);
    panel.setOutlineColor(Color(80, 80, 120));
    panel.setPosition((window.getSize().x - 500) / 2, 
                     (window.getSize().y - panelHeight) / 2);
    
    // Title
    Text tTitle("GAME OVER", font, 40);
    tTitle.setFillColor(Color::White);
    tTitle.setStyle(Text::Bold);
    FloatRect titleBounds = tTitle.getLocalBounds();
    tTitle.setOrigin(titleBounds.left + titleBounds.width / 2.0f,
                     titleBounds.top + titleBounds.height / 2.0f);
    tTitle.setPosition(window.getSize().x / 2, panel.getPosition().y + 40);
    
    // High Score Banner (animated)
    Text highScoreBanner("", font, 32);
    RectangleShape highScoreBG;
    if (isNewHighScore) {
        highScoreBanner.setString("🏆 NEW HIGH SCORE! 🏆");
        highScoreBanner.setFillColor(Color(255, 215, 0)); // Gold
        highScoreBanner.setStyle(Text::Bold);
        FloatRect hsBounds = highScoreBanner.getLocalBounds();
        highScoreBanner.setOrigin(hsBounds.left + hsBounds.width / 2.0f,
                                   hsBounds.top + hsBounds.height / 2.0f);
        highScoreBanner.setPosition(window.getSize().x / 2, panel.getPosition().y + 90);
        
        // Background for banner
        highScoreBG.setSize(Vector2f(450, 50));
        highScoreBG.setPosition((window.getSize().x - 450) / 2, panel.getPosition().y + 70);
        highScoreBG.setFillColor(Color(50, 50, 80, 200));
        highScoreBG.setOutlineThickness(2);
        highScoreBG.setOutlineColor(Color(255, 215, 0));
    }
    
    // Scores
    float scoreYStart = isNewHighScore ? 150 : 90;
    
    char scoreText[200];
    sprintf(scoreText, "Player 1 Score: %d", finalScoreP1);
    Text tP1(scoreText, font, 22);
    tP1.setFillColor(isNewHighScore ? Color(255, 215, 0) : Color::White);
    if (isNewHighScore) tP1.setStyle(Text::Bold);
    FloatRect p1Bounds = tP1.getLocalBounds();
    tP1.setOrigin(p1Bounds.left + p1Bounds.width / 2.0f,
                  p1Bounds.top + p1Bounds.height / 2.0f);
    tP1.setPosition(window.getSize().x / 2, panel.getPosition().y + scoreYStart);
    
    Text tP2("", font, 22);
    if (enableMultiplayer) {
        char s2[100];
        sprintf(s2, "Player 2 Score: %d", finalScoreP2);
        tP2.setString(s2);
        tP2.setFillColor(Color::White);
        FloatRect p2Bounds = tP2.getLocalBounds();
        tP2.setOrigin(p2Bounds.left + p2Bounds.width / 2.0f,
                      p2Bounds.top + p2Bounds.height / 2.0f);
        tP2.setPosition(window.getSize().x / 2, panel.getPosition().y + scoreYStart + 40);
    }
    
    // Previous best score display
    Text prevBestText("", font, 16);
    if (previousBestScore > 0 && !isNewHighScore) {
        char prevText[100];
        sprintf(prevText, "Previous Best: %d", previousBestScore);
        prevBestText.setString(prevText);
        prevBestText.setFillColor(Color(200, 200, 200));
        FloatRect prevBounds = prevBestText.getLocalBounds();
        prevBestText.setOrigin(prevBounds.left + prevBounds.width / 2.0f,
                               prevBounds.top + prevBounds.height / 2.0f);
        prevBestText.setPosition(window.getSize().x / 2, 
                                panel.getPosition().y + scoreYStart + (enableMultiplayer ? 80 : 40));
    }
    
    // Top 10 Badge
    Text top10Badge("", font, 18);
    if (isInTop10) {
        top10Badge.setString("★ TOP 10 PLAYER ★");
        top10Badge.setFillColor(Color(100, 255, 100));
        top10Badge.setStyle(Text::Bold);
        FloatRect badgeBounds = top10Badge.getLocalBounds();
        top10Badge.setOrigin(badgeBounds.left + badgeBounds.width / 2.0f,
                            badgeBounds.top + badgeBounds.height / 2.0f);
        top10Badge.setPosition(window.getSize().x / 2,
                              panel.getPosition().y + scoreYStart + (enableMultiplayer ? 120 : 80));
    }
    
    // Buttons
    float buttonY = panel.getPosition().y + panelHeight - 140;
    
    RectangleShape btnPlay(Vector2f(200, 45));
    RectangleShape btnMenu(Vector2f(200, 45));
    RectangleShape btnQuit(Vector2f(200, 45));
    
    float px = panel.getPosition().x + 150;
    
    btnPlay.setPosition(px, buttonY);
    btnMenu.setPosition(px, buttonY + 50);
    btnQuit.setPosition(px, buttonY + 100);
    
    auto styleBtn = [](RectangleShape& b, Color c) {
        b.setFillColor(c);
        b.setOutlineThickness(2);
        b.setOutlineColor(Color(c.r - 30, c.g - 30, c.b - 30));
    };
    
    styleBtn(btnPlay, Color(60, 180, 60));
    styleBtn(btnMenu, Color(60, 120, 200));
    styleBtn(btnQuit, Color(200, 60, 60));
    
    // Button labels
    Text lPlay("Play Again", font, 20);
    Text lMenu("Main Menu", font, 20);
    Text lQuit("Quit", font, 20);
    
    auto setLabel = [](Text& t, RectangleShape& b) {
        FloatRect bounds = t.getLocalBounds();
        t.setOrigin(bounds.left + bounds.width / 2.0f,
                   bounds.top + bounds.height / 2.0f);
        t.setPosition(b.getPosition().x + b.getSize().x / 2,
                     b.getPosition().y + b.getSize().y / 2);
        t.setFillColor(Color::White);
        t.setStyle(Text::Bold);
    };
    
    setLabel(lPlay, btnPlay);
    setLabel(lMenu, btnMenu);
    setLabel(lQuit, btnQuit);
    
    // Animation clock
    Clock animClock;
    
    bool endMenuOpen = true;
    int returnCode = finalScoreP1;
    
    while (endMenuOpen && window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) {
                window.close();
                endMenuOpen = false;
                break;
            }
            
            if (e.type == Event::MouseButtonPressed && 
                e.mouseButton.button == Mouse::Left) {
                Vector2f mp((float)e.mouseButton.x, (float)e.mouseButton.y);
                
                if (btnPlay.getGlobalBounds().contains(mp)) {
                    returnCode = 100; // Play again
                    endMenuOpen = false;
                    break;
                }
                
                if (btnMenu.getGlobalBounds().contains(mp)) {
                    returnCode = -99; // Main menu
                    endMenuOpen = false;
                    break;
                }
                
                if (btnQuit.getGlobalBounds().contains(mp)) {
                    returnCode = -1; // Quit
                    endMenuOpen = false;
                    window.close();
                    break;
                }
            }
        }
        
        // Hover effects
        Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
        
        if (btnPlay.getGlobalBounds().contains(mousePos))
            styleBtn(btnPlay, Color(80, 220, 80));
        else
            styleBtn(btnPlay, Color(60, 180, 60));
        
        if (btnMenu.getGlobalBounds().contains(mousePos))
            styleBtn(btnMenu, Color(80, 150, 230));
        else
            styleBtn(btnMenu, Color(60, 120, 200));
        
        if (btnQuit.getGlobalBounds().contains(mousePos))
            styleBtn(btnQuit, Color(230, 80, 80));
        else
            styleBtn(btnQuit, Color(200, 60, 60));
        
        // Render
        window.clear();
        window.draw(overlay);
        window.draw(panel);
        window.draw(tTitle);
        
        // Animated high score banner
        if (isNewHighScore) {
            float time = animClock.getElapsedTime().asSeconds();
            
            // Pulsing effect
            float scale = 1.0f + 0.1f * sin(time * 3.0f);
            highScoreBanner.setScale(scale, scale);
            
            // Color shift (gold to yellow)
            int colorShift = static_cast<int>(20 * sin(time * 4.0f));
            highScoreBanner.setFillColor(Color(255, 215 + colorShift, colorShift));
            
            // Outline pulse
            float outlineAlpha = 150 + 105 * sin(time * 2.0f);
            highScoreBG.setOutlineColor(Color(255, 215, 0, static_cast<sf::Uint8>(outlineAlpha)));
            
            window.draw(highScoreBG);
            window.draw(highScoreBanner);
        }
        
        window.draw(tP1);
        if (enableMultiplayer) window.draw(tP2);
        
        if (previousBestScore > 0 && !isNewHighScore) {
            window.draw(prevBestText);
        }
        
        if (isInTop10) {
            // Pulse the top 10 badge
            float time = animClock.getElapsedTime().asSeconds();
            float badgeScale = 1.0f + 0.05f * sin(time * 2.5f);
            top10Badge.setScale(badgeScale, badgeScale);
            window.draw(top10Badge);
        }
        
        window.draw(btnPlay);
        window.draw(btnMenu);
        window.draw(btnQuit);
        
        window.draw(lPlay);
        window.draw(lMenu);
        window.draw(lQuit);
        
        window.display();
    }
    
    return returnCode;
}

// ---------- Types ----------
struct Enemy {
    // float-precision position and velocity for smooth movement
    float xf, yf;
    float vx, vy;   // pixels per tick
    int frozen;
    void init() {
        // spawn inside grid, centered in tile
        int gx = 2 + rand() % (N - 4);
        int gy = 2 + rand() % (M - 4);
        xf = gx * TS + TS/2.0f;
        yf = gy * TS + TS/2.0f;
        // velocity per tick: 2..5 px/tick
        float spdX = 2.0f + (rand() % 4); // 2..5
        float spdY = 2.0f + (rand() % 4);
        vx = ((rand()%2)==0 ? -1.0f : 1.0f) * spdX;
        vy = ((rand()%2)==0 ? -1.0f : 1.0f) * spdY;
        frozen = 0;
    }
    void move() {
        if (frozen) return;

        // update position
        xf += vx;
        yf += vy;

        // clamp to world bounds and reflect
        if (xf < 0) { xf = 0; vx = -vx; }
        if (xf >= N*TS) { xf = N*TS - 1; vx = -vx; }
        if (yf < 0) { yf = 0; vy = -vy; }
        if (yf >= M*TS) { yf = M*TS - 1; vy = -vy; }

        int cx = (int)(xf / TS);
        int cy = (int)(yf / TS);

        // If inside a filled tile, step back on the axis that caused collision and reverse that velocity
        if (cy >= 0 && cy < M && cx >= 0 && cx < N && grid[cy][cx] == 1) {
            // try separate axis rollback heuristics
            // step back on x first, test, otherwise roll back y
            xf -= vx;
            cx = (int)(xf / TS);
            if (cx >= 0 && cx < N && grid[cy][cx] != 1) {
                vx = -vx;
                xf += vx * 0.5f; // nudge outward
            } else {
                // revert x again and try y
                xf += vx; // restore
                yf -= vy;
                cy = (int)(yf / TS);
                if (cy >= 0 && cy < M && grid[cy][cx] != 1) {
                    vy = -vy;
                    yf += vy * 0.5f;
                } else {
                    // fallback: flip both
                    xf += vx; yf += vy; // restore both
                    vx = -vx; vy = -vy;
                    xf += vx; yf += vy;
                }
            }
        }

        // final safety: if still stuck, push out toward nearest empty neighbor
        cx = (int)(xf / TS); cy = (int)(yf / TS);
        if (cx >= 0 && cx < N && cy >= 0 && cy < M && grid[cy][cx] == 1) {
            if (cx-1 >= 0 && grid[cy][cx-1] == 0) xf -= TS*0.5f;
            else if (cx+1 < N && grid[cy][cx+1] == 0) xf += TS*0.5f;
            else if (cy-1 >= 0 && grid[cy-1][cx] == 0) yf -= TS*0.5f;
            else if (cy+1 < M && grid[cy+1][cx] == 0) yf += TS*0.5f;
            else {
                // extreme fallback: flip direction
                vx = -vx; vy = -vy;
                xf += vx; yf += vy;
            }
        }
    }
};

struct PowerOnMap {
    int gy, gx;
    int type;
    int active;
    PowerOnMap() { gy=gx=-1; type=PT_NONE; active=0; }
};

struct GamePlayer {
    int gx, gy;
    int dx, dy;
    int score;
    int trailCount;
    int powerInv;
    int shield;
    float shieldUntil;
    int alive;
    char username[64];
    GamePlayer(){ gx=gy=dx=dy=0; score=0; trailCount=0; powerInv=0; shield=0; shieldUntil=0.0f; alive=1; username[0]=0; }
};

// ------------------- helper functions -------------------
static void resetGridAndOwners() {
    for (int i=0;i<M;i++) for (int j=0;j<N;j++) {
        grid[i][j] = (i==0 || j==0 || i==M-1 || j==N-1) ? 1 : 0;
        ownerGrid[i][j] = 0;
    }
}

// iterative flood-fill using manual stack (avoids recursion)
static void floodMarkIterative(int startY, int startX) {
    if (startY < 0 || startY >= M || startX < 0 || startX >= N) return;
    if (grid[startY][startX] != 0) return;

    static int stackY[M * N];
    static int stackX[M * N];
    int top = 0;

    stackY[top] = startY;
    stackX[top] = startX;
    top++;

    while (top > 0) {
        top--;
        int y = stackY[top];
        int x = stackX[top];
        if (y < 0 || y >= M || x < 0 || x >= N) continue;
        if (grid[y][x] != 0) continue;
        grid[y][x] = -1;
        // push neighbors
        if (y-1 >= 0 && grid[y-1][x] == 0) { stackY[top] = y-1; stackX[top] = x; top++; }
        if (y+1 < M  && grid[y+1][x] == 0) { stackY[top] = y+1; stackX[top] = x; top++; }
        if (x-1 >= 0 && grid[y][x-1] == 0) { stackY[top] = y; stackX[top] = x-1; top++; }
        if (x+1 < N  && grid[y][x+1] == 0) { stackY[top] = y; stackX[top] = x+1; top++; }
    }
}

// finalize: convert remaining zeros to filled (1), convert -1 back to 0 (enemy reachable),
// and convert trails (2) to filled (1)
static void finalizeFloodAndTrails() {
    for (int i=0;i<M;i++) {
        for (int j=0;j<N;j++) {
            if (grid[i][j] == 0) {
                grid[i][j] = 1;
                ownerGrid[i][j] = 0;
            } else if (grid[i][j] == -1) {
                grid[i][j] = 0;
                ownerGrid[i][j] = 0;
            } else if (grid[i][j] == 2) {
                grid[i][j] = 1;
                ownerGrid[i][j] = 0;
            }
        }
    }
}

static int countOnes() {
    int c = 0;
    for (int i=0;i<M;i++) for (int j=0;j<N;j++) if (grid[i][j] == 1) c++;
    return c;
}

// inventory persistence (username:count)
static void savePowerupInventory(const char *username, int count) {
    std::ifstream fin("data/inventory.txt");
    std::ofstream fout("data/temp_inv.txt");
    char line[256];
    if (fin) {
        while (fin.getline(line,256)) {
            char *sep = std::strchr(line, ':');
            if (!sep) continue;
            int len = sep - line;
            if (len == (int)std::strlen(username) && std::strncmp(line, username, len) == 0) {
                continue; // skip old entry for this user
            } else {
                fout << line << "\n";
            }
        }
        fin.close();
    }
    fout << username << ":" << count << "\n";
    fout.close();
    remove("data/inventory.txt");
    rename("data/temp_inv.txt","data/inventory.txt");
}

static int loadPowerupInventory(const char *username) {
    std::ifstream fin("data/inventory.txt");
    if (!fin) return 0;
    char line[256];
    while (fin.getline(line,256)) {
        char *sep = std::strchr(line,':');
        if (!sep) continue;
        int len = sep - line;
        if (len == (int)std::strlen(username) && std::strncmp(line, username, len) == 0) {
            int v = atoi(sep+1);
            fin.close();
            return v;
        }
    }
    fin.close();
    return 0;
}

// find user index for matchmaking
static int findUserIndex(const char *username) {
    std::ifstream fin("data/users.txt");
    if (!fin) return -1;
    char line[512];
    int idx = 0;
    while (fin.getline(line,512)) {
        char *c = std::strchr(line, ',');
        if (!c) { idx++; continue; }
        int len = c - line;
        if (len == (int)std::strlen(username) && std::strncmp(line, username, len) == 0) { fin.close(); return idx; }
        idx++;
    }
    fin.close();
    return -1;
}

// fallback leaderboard append (not used normally because lbptr handles persistence)
static void submitScoreFile(const char *username, int score) {
    std::ofstream out("data/leaderboard.txt", std::ios::app);
    if (!out) return;
    out << username << " " << score << "\n";
    out.close();
}


// Convert current game state to SaveGame format
static void captureGameState(GameState& state, 
                             const char* username1,
                             const char* username2,
                             bool enableMultiplayer,
                             int grid[25][40],
                             int ownerGrid[25][40],
                             Enemy enemies[],
                             int enemyCount,
                             PowerOnMap powerMap[],
                             GamePlayer players[],
                             int rewardCounter[],
                             int captureThreshold[],
                             int highestPowerAward[],
                             int enemiesFrozen,
                             float enemiesFrozenUntil,
                             int playerFrozen[],
                             float playerFrozenUntil[],
                             float lastPowerSpawn,
                             float gameTime,
                             const char* saveID) {
    
    // Save metadata
    strncpy(state.saveID, saveID, 31);
    state.saveID[31] = '\0';
    
    strncpy(state.playerName, username1, 63);
    state.playerName[63] = '\0';
    
    state.timestamp = time(0);
    state.isMultiplayer = enableMultiplayer;
    
    // Copy grid data
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 40; j++) {
            state.grid[i][j] = grid[i][j];
            state.ownerGrid[i][j] = ownerGrid[i][j];
        }
    }
    
    // Copy player data
    for (int p = 0; p < 2; p++) {
        state.players[p].gx = players[p].gx;
        state.players[p].gy = players[p].gy;
        state.players[p].dx = players[p].dx;
        state.players[p].dy = players[p].dy;
        state.players[p].score = players[p].score;
        state.players[p].trailCount = players[p].trailCount;
        state.players[p].powerInv = players[p].powerInv;
        state.players[p].shield = players[p].shield;
        state.players[p].shieldUntil = players[p].shieldUntil;
        state.players[p].alive = players[p].alive;
        strncpy(state.players[p].username, players[p].username, 63);
        state.players[p].username[63] = '\0';
    }
    
    // Copy enemy data
    state.enemyCount = enemyCount;
    for (int e = 0; e < ENEMY_COUNT; e++) {
        state.enemies[e].xf = enemies[e].xf;
        state.enemies[e].yf = enemies[e].yf;
        state.enemies[e].vx = enemies[e].vx;
        state.enemies[e].vy = enemies[e].vy;
        state.enemies[e].frozen = enemies[e].frozen;
    }
    
    state.enemiesFrozen = enemiesFrozen;
    state.enemiesFrozenUntil = enemiesFrozenUntil;
    
    // Copy power-up data
    for (int i = 0; i < 12; i++) {
        state.powerMap[i].gy = powerMap[i].gy;
        state.powerMap[i].gx = powerMap[i].gx;
        state.powerMap[i].type = powerMap[i].type;
        state.powerMap[i].active = powerMap[i].active;
    }
    
    state.lastPowerSpawn = lastPowerSpawn;
    
    // Copy frozen states
    state.playerFrozen[0] = playerFrozen[0];
    state.playerFrozen[1] = playerFrozen[1];
    state.playerFrozenUntil[0] = playerFrozenUntil[0];
    state.playerFrozenUntil[1] = playerFrozenUntil[1];
    
    // Copy reward counters
    state.rewardCounter[0] = rewardCounter[0];
    state.rewardCounter[1] = rewardCounter[1];
    state.captureThreshold[0] = captureThreshold[0];
    state.captureThreshold[1] = captureThreshold[1];
    state.highestPowerAward[0] = highestPowerAward[0];
    state.highestPowerAward[1] = highestPowerAward[1];
    
    state.gameTime = gameTime;
}

// Restore game state from saved data
static void restoreGameState(const GameState& state,
                            int grid[25][40],
                            int ownerGrid[25][40],
                            Enemy enemies[],
                            int& enemyCount,
                            PowerOnMap powerMap[],
                            GamePlayer players[],
                            int rewardCounter[],
                            int captureThreshold[],
                            int highestPowerAward[],
                            int& enemiesFrozen,
                            float& enemiesFrozenUntil,
                            int playerFrozen[],
                            float playerFrozenUntil[],
                            float& lastPowerSpawn) {

    
    // Restore grid
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 40; j++) {
            grid[i][j] = state.grid[i][j];
            ownerGrid[i][j] = state.ownerGrid[i][j];
        }
    }
    
    // Restore players
    for (int p = 0; p < 2; p++) {
        players[p].gx = state.players[p].gx;
        players[p].gy = state.players[p].gy;
        players[p].dx = state.players[p].dx;
        players[p].dy = state.players[p].dy;
        players[p].score = state.players[p].score;
        players[p].trailCount = state.players[p].trailCount;
        players[p].powerInv = state.players[p].powerInv;
        players[p].shield = state.players[p].shield;
        players[p].shieldUntil = state.players[p].shieldUntil;
        players[p].alive = state.players[p].alive;
        strncpy(players[p].username, state.players[p].username, 63);
        players[p].username[63] = '\0';
    }
    
    // Restore enemies
    enemyCount = state.enemyCount;
    for (int e = 0; e < ENEMY_COUNT; e++) {
        enemies[e].xf = state.enemies[e].xf;
        enemies[e].yf = state.enemies[e].yf;
        enemies[e].vx = state.enemies[e].vx;
        enemies[e].vy = state.enemies[e].vy;
        enemies[e].frozen = state.enemies[e].frozen;
    }
    
    enemiesFrozen = state.enemiesFrozen;
    enemiesFrozenUntil = state.enemiesFrozenUntil;
    
    // Restore power-ups
    for (int i = 0; i < 12; i++) {
        powerMap[i].gy = state.powerMap[i].gy;
        powerMap[i].gx = state.powerMap[i].gx;
        powerMap[i].type = state.powerMap[i].type;
        powerMap[i].active = state.powerMap[i].active;
    }
    
    lastPowerSpawn = state.lastPowerSpawn;
    
    // Restore frozen states
    playerFrozen[0] = state.playerFrozen[0];
    playerFrozen[1] = state.playerFrozen[1];
    playerFrozenUntil[0] = state.playerFrozenUntil[0];
    playerFrozenUntil[1] = state.playerFrozenUntil[1];
    
    // Restore reward counters
    rewardCounter[0] = state.rewardCounter[0];
    rewardCounter[1] = state.rewardCounter[1];
    captureThreshold[0] = state.captureThreshold[0];
    captureThreshold[1] = state.captureThreshold[1];
    highestPowerAward[0] = state.highestPowerAward[0];
    highestPowerAward[1] = state.highestPowerAward[1];
}


static int showPauseMenu(RenderWindow& window, Font& font) {
    // Overlay
    RectangleShape overlay(Vector2f(window.getSize().x, window.getSize().y));
    overlay.setFillColor(Color(0, 0, 0, 150));
    
    // Panel
    RectangleShape panel(Vector2f(400, 350));
    panel.setFillColor(Color(40, 40, 60));
    panel.setOutlineThickness(3);
    panel.setOutlineColor(Color(100, 100, 150));
    panel.setPosition((window.getSize().x - 400) / 2, (window.getSize().y - 350) / 2);
    
    // Title
    Text title("PAUSED", font, 40);
    title.setFillColor(Color::White);
    title.setStyle(Text::Bold);
    FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin(titleBounds.left + titleBounds.width / 2.0f,
                   titleBounds.top + titleBounds.height / 2.0f);
    title.setPosition(window.getSize().x / 2, panel.getPosition().y + 50);
    
    // Buttons
    RectangleShape btnResume(Vector2f(250, 50));
    RectangleShape btnSave(Vector2f(250, 50));
    RectangleShape btnSaveQuit(Vector2f(250, 50));
    RectangleShape btnQuit(Vector2f(250, 50));
    
    float px = panel.getPosition().x + 75;
    float py = panel.getPosition().y + 120;
    
    btnResume.setPosition(px, py);
    btnSave.setPosition(px, py + 60);
    btnSaveQuit.setPosition(px, py + 120);
    btnQuit.setPosition(px, py + 180);
    
    auto styleBtn = [](RectangleShape& b, Color c) {
        b.setFillColor(c);
        b.setOutlineThickness(2);
        b.setOutlineColor(Color(c.r - 30, c.g - 30, c.b - 30));
    };
    
    styleBtn(btnResume, Color(50, 150, 50));
    styleBtn(btnSave, Color(50, 100, 200));
    styleBtn(btnSaveQuit, Color(200, 150, 50));
    styleBtn(btnQuit, Color(200, 50, 50));
    
    // Button texts
    Text lResume("Resume Game", font, 20);
    Text lSave("Save Game", font, 20);
    Text lSaveQuit("Save & Quit", font, 20);
    Text lQuit("Quit (No Save)", font, 20);
    
    auto centerText = [](Text& t, RectangleShape& b) {
        FloatRect bounds = t.getLocalBounds();
        t.setOrigin(bounds.left + bounds.width / 2.0f,
                   bounds.top + bounds.height / 2.0f);
        t.setPosition(b.getPosition().x + b.getSize().x / 2,
                     b.getPosition().y + b.getSize().y / 2);
        t.setFillColor(Color::White);
    };
    
    centerText(lResume, btnResume);
    centerText(lSave, btnSave);
    centerText(lSaveQuit, btnSaveQuit);
    centerText(lQuit, btnQuit);
    
    int choice = -1;
    
    while (window.isOpen() && choice == -1) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) {
                return 2; // Quit
            }
            
            if (e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) {
                return 0; // Resume
            }
            
            if (e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
                Vector2f mp(e.mouseButton.x, e.mouseButton.y);
                
                if (btnResume.getGlobalBounds().contains(mp)) choice = 0;
                else if (btnSave.getGlobalBounds().contains(mp)) choice = 1;
                else if (btnSaveQuit.getGlobalBounds().contains(mp)) choice = 3;
                else if (btnQuit.getGlobalBounds().contains(mp)) choice = 2;
            }
        }
        
        // Hover effects
        Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
        
        if (btnResume.getGlobalBounds().contains(mousePos))
            btnResume.setFillColor(Color(70, 180, 70));
        else
            styleBtn(btnResume, Color(50, 150, 50));
            
        if (btnSave.getGlobalBounds().contains(mousePos))
            btnSave.setFillColor(Color(70, 130, 230));
        else
            styleBtn(btnSave, Color(50, 100, 200));
            
        if (btnSaveQuit.getGlobalBounds().contains(mousePos))
            btnSaveQuit.setFillColor(Color(230, 180, 70));
        else
            styleBtn(btnSaveQuit, Color(200, 150, 50));
            
        if (btnQuit.getGlobalBounds().contains(mousePos))
            btnQuit.setFillColor(Color(230, 70, 70));
        else
            styleBtn(btnQuit, Color(200, 50, 50));
        
        // Draw
        window.clear();
        // Draw game state in background (frozen)
        window.draw(overlay);
        window.draw(panel);
        window.draw(title);
        window.draw(btnResume);
        window.draw(btnSave);
        window.draw(btnSaveQuit);
        window.draw(btnQuit);
        window.draw(lResume);
        window.draw(lSave);
        window.draw(lSaveQuit);
        window.draw(lQuit);
        window.display();
    }
    
    return choice;
}

int GameEngine::runGameFromSave(GameState& savedState,
                                Leaderboard *lbptr, 
                                Matchmaking *mmptr, 
                                Inventory *invptr,
                                Themes *themesTree,
                                int themeID)
{
    // Get theme colors
    ThemeColors activeTheme;
    if (themesTree) {
        ThemeNode* themeNode = themesTree->searchTheme(themeID);
        if (themeNode) {
            activeTheme = themeNode->colors;
            std::cout << "Applied theme: " << themeNode->name << std::endl;
        }
    }

    // SFML Window
    RenderWindow window(VideoMode(N*TS, M*TS), "Xonix - Loaded Game");
    window.setFramerateLimit(60);

    Texture tTile, tGame, tEnemy, tPower;
    tTile.loadFromFile("images/tiles.png");
    tGame.loadFromFile("images/gameover.png");
    tEnemy.loadFromFile("images/enemy.png");
    tPower.loadFromFile("images/powerup.png");

    Sprite sTile(tTile), sGame(tGame), sEnemy(tEnemy), sPower(tPower);
    sEnemy.setOrigin(20,20);

    // Restore game state from saved data
    Enemy enemies[MAX_ENEMIES];
    PowerOnMap powerMap[MAX_POWER_ON_MAP];
    GamePlayer players[2];
    int rewardCounter[2];
    int captureThreshold[2];
    int highestPowerAward[2];
    int enemiesFrozen;
    float enemiesFrozenUntil;
    int playerFrozen[2];
    float playerFrozenUntil[2];
    float lastPowerSpawn;
    int enemyCount;
    
    // Call restore function
    restoreGameState(savedState, grid, ownerGrid, enemies, enemyCount,
                    powerMap, players, rewardCounter, captureThreshold,
                    highestPowerAward, enemiesFrozen, enemiesFrozenUntil,
                    playerFrozen, playerFrozenUntil, lastPowerSpawn);
    
    bool enableMultiplayer = savedState.isMultiplayer;
    const char* username1 = savedState.playerName;
    const char* username2 = enableMultiplayer ? savedState.players[1].username : nullptr;

    Clock globalClock;
    Clock moveClock;
    float moveDelay = 0.03f;

    bool gameRunning = true;

    Font uiFont;
    bool fontLoaded = false;
    if (uiFont.loadFromFile("fonts/arial.ttf")) fontLoaded = true;

    auto spawnPower = [&]() {
        int slot=-1;
        for (int i=0;i<MAX_POWER_ON_MAP;i++) if (!powerMap[i].active){ slot=i; break; }
        if (slot == -1) return;
        int tries=0;
        while (tries++ < 300) {
            int gy = 1 + rand() % (M-2);
            int gx = 1 + rand() % (N-2);
            if (grid[gy][gx] == 0) { 
                powerMap[slot].gy = gy; 
                powerMap[slot].gx = gx; 
                powerMap[slot].type = (rand()%3==0?PT_SHIELD:PT_FREEZE); 
                powerMap[slot].active = 1; 
                break; 
            }
        }
    };

    // ===== MAIN GAME LOOP =====
    while (window.isOpen()) {
        Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == Event::Closed) { 
                window.close(); 
                break; 
            }
            if (ev.type == Event::KeyPressed) {
                if (ev.key.code == Keyboard::Escape) { 
                    gameRunning = false; 
                }
                
                // PAUSE MENU with SAVE
                if (ev.key.code == Keyboard::P) {
                    int pauseChoice = showPauseMenu(window, uiFont);
                    
                    if (pauseChoice == 0) {
                        // Resume
                        moveClock.restart();
                    }
                    else if (pauseChoice == 1) {
                        // Save game
                        SaveGameManager sgm;
                        GameState saveState;
                        
                        string saveID = savedState.saveID; // Keep same save ID
                        
                        captureGameState(saveState, username1, username2, enableMultiplayer,
                                        grid, ownerGrid, enemies, enemyCount, powerMap,
                                        players, rewardCounter, captureThreshold, highestPowerAward,
                                        enemiesFrozen, enemiesFrozenUntil, playerFrozen, playerFrozenUntil,
                                        lastPowerSpawn, globalClock.getElapsedTime().asSeconds(),
                                        saveID.c_str());
                        
                        if (sgm.saveGame(saveState)) {
                            cout << "\n✓ Game saved!\n";
                        }
                        
                        moveClock.restart();
                    }
                    else if (pauseChoice == 2) {
    // Quit without saving
    gameRunning = false;
    window.close();  // ADD THIS LINE
    break;
}
                  else if (pauseChoice == 3) {
    // Save and quit
    SaveGameManager sgm;
    GameState saveState;
    
    string saveID = savedState.saveID;
    
    captureGameState(saveState, username1, username2, enableMultiplayer,
                    grid, ownerGrid, enemies, enemyCount, powerMap,
                    players, rewardCounter, captureThreshold, highestPowerAward,
                    enemiesFrozen, enemiesFrozenUntil, playerFrozen, playerFrozenUntil,
                    lastPowerSpawn, globalClock.getElapsedTime().asSeconds(),
                    saveID.c_str());
    
    if (sgm.saveGame(saveState)) {
        cout << "\n✓ Game saved!\n";
    }
    
    gameRunning = false;
    window.close();  // ADD THIS LINE
    break;
}
                }
                
                // Power-up usage
                if (ev.key.code == Keyboard::Space && players[0].powerInv > 0) {
                    players[0].powerInv--; 
                    enemiesFrozen = 1; 
                    enemiesFrozenUntil = globalClock.getElapsedTime().asSeconds() + POWER_FREEZE_DURATION;
                    for (int e = 0; e < ENEMY_COUNT; e++) enemies[e].frozen = 1;
                    if (enableMultiplayer) { 
                        playerFrozen[1] = 1; 
                        playerFrozenUntil[1] = globalClock.getElapsedTime().asSeconds() + POWER_FREEZE_DURATION; 
                    }
                }
                if (enableMultiplayer && ev.key.code == Keyboard::Enter && players[1].powerInv > 0) {
                    players[1].powerInv--; 
                    enemiesFrozen = 1; 
                    enemiesFrozenUntil = globalClock.getElapsedTime().asSeconds() + POWER_FREEZE_DURATION;
                    for (int e = 0; e < ENEMY_COUNT; e++) enemies[e].frozen = 1;
                    playerFrozen[0] = 1; 
                    playerFrozenUntil[0] = globalClock.getElapsedTime().asSeconds() + POWER_FREEZE_DURATION;
                }
            }
        }

        if (!window.isOpen()) break;

        float now = globalClock.getElapsedTime().asSeconds();
        if (now - lastPowerSpawn >= POWER_SPAWN_INTERVAL) { 
            spawnPower(); 
            lastPowerSpawn = now; 
        }

        if (enemiesFrozen && now >= enemiesFrozenUntil) { 
            enemiesFrozen = 0; 
            for (int e = 0; e < ENEMY_COUNT; e++) enemies[e].frozen = 0; 
        }
        for (int p = 0; p < 2; p++) 
            if (playerFrozen[p] && now >= playerFrozenUntil[p]) 
                playerFrozen[p] = 0;

        // --- INPUT HANDLING ---
        if (!playerFrozen[0]) {
            if (Keyboard::isKeyPressed(Keyboard::Left))  { players[0].dx = -1; players[0].dy = 0; }
            if (Keyboard::isKeyPressed(Keyboard::Right)) { players[0].dx = 1;  players[0].dy = 0; }
            if (Keyboard::isKeyPressed(Keyboard::Up))    { players[0].dx = 0;  players[0].dy = -1; }
            if (Keyboard::isKeyPressed(Keyboard::Down))  { players[0].dx = 0;  players[0].dy = 1; }
        }
        if (enableMultiplayer && !playerFrozen[1]) {
            if (Keyboard::isKeyPressed(Keyboard::Q)) { players[1].dx = 0;  players[1].dy = -1; }
            if (Keyboard::isKeyPressed(Keyboard::G)) { players[1].dx = 1;  players[1].dy = 0; }
            if (Keyboard::isKeyPressed(Keyboard::A)) { players[1].dx = -1; players[1].dy = 0; }
            if (Keyboard::isKeyPressed(Keyboard::X)) { players[1].dx = 0;  players[1].dy = 1; }
        }

        // --- MOVEMENT TICK ---
        if (moveClock.getElapsedTime().asSeconds() >= moveDelay && gameRunning) {
            moveClock.restart();
            int playerCount = enableMultiplayer ? 2 : 1;

            // Store previous positions for collision detection
            int prevGX[2] = { players[0].gx, players[1].gx };
            int prevGY[2] = { players[0].gy, players[1].gy };

            for (int p = 0; p < playerCount; p++) {
                if (!players[p].alive) continue;

                int nx = players[p].gx + players[p].dx;
                int ny = players[p].gy + players[p].dy;

                // Clamp inside grid
                if (nx < 0) nx = 0; if (nx > N-1) nx = N-1;
                if (ny < 0) ny = 0; if (ny > M-1) ny = M-1;

                // --- Collision & Trail ---
                if (enableMultiplayer && players[1-p].alive) {
                    bool otherConstructing = grid[players[1-p].gy][players[1-p].gx] == 2;
                    bool selfConstructing = grid[players[p].gy][players[p].gx] == 2 || (nx != players[p].gx || ny != players[p].gy);

                    if (nx == players[1-p].gx && ny == players[1-p].gy) {
                        if (selfConstructing && otherConstructing) { players[p].alive = 0; players[1-p].alive = 0; }
                        else if (selfConstructing) players[p].alive = 0;
                        else if (otherConstructing) players[1-p].alive = 0;
                    }
                }
                if (!players[p].alive) continue;

                if (grid[ny][nx] == 2 && players[p].shield == 0) {
                    int owner = ownerGrid[ny][nx];
                    if (owner == 1) players[0].alive = 0;
                    else if (owner == 2) players[1].alive = 0;
                } else {
                    if (grid[ny][nx] == 0) { grid[ny][nx] = 2; ownerGrid[ny][nx] = p+1; players[p].trailCount++; }
                    players[p].gx = nx; players[p].gy = ny;
                }

                // --- Finalize stroke ---
                if (grid[players[p].gy][players[p].gx] == 1 && players[p].trailCount > 0) {
                    int pre = countOnes();
                    for (int e = 0; e < ENEMY_COUNT; e++) {
                        int egx = (int)(enemies[e].xf / TS);
                        int egy = (int)(enemies[e].yf / TS);
                        if (egx >= 0 && egx < N && egy >= 0 && egy < M) floodMarkIterative(egy, egx);
                    }
                    finalizeFloodAndTrails();
                    for (int r = 0; r < M; r++) for (int c = 0; c < N; c++) if (grid[r][c] == 1) ownerGrid[r][c] = 0;

                    int post = countOnes();
                    int areaCaptured = post - pre; if (areaCaptured < 0) areaCaptured = 0;
                    int totalCaptured = players[p].trailCount + areaCaptured; if (totalCaptured < 0) totalCaptured = 0;
                    int gained = totalCaptured;

                    if (rewardCounter[p] >= 5) {
                        if (totalCaptured > 5) { gained *= 4; rewardCounter[p]++; }
                    } else {
                        if (totalCaptured > captureThreshold[p]) { gained *= 2; rewardCounter[p]++; if (rewardCounter[p] >= 3) captureThreshold[p] = 5; }
                    }

                    players[p].score += gained;

                    if (players[p].score >= 50 && highestPowerAward[p] < 50) { players[p].powerInv++; highestPowerAward[p] = 50; }
                    if (players[p].score >= 70 && highestPowerAward[p] < 70) { players[p].powerInv++; highestPowerAward[p] = 70; }
                    if (players[p].score >= 100 && highestPowerAward[p] < 100) { players[p].powerInv++; highestPowerAward[p] = 100; }
                    if (players[p].score >= 130 && highestPowerAward[p] < 130) { players[p].powerInv++; highestPowerAward[p] = 130; }
                    if (players[p].score > 130) {
                        int extra = (players[p].score - 130) / 30;
                        int awarded = (highestPowerAward[p] > 130) ? ((highestPowerAward[p]-130)/30) : 0;
                        while (awarded < extra) { players[p].powerInv++; awarded++; highestPowerAward[p] = 130 + awarded*30; }
                    }
                    players[p].trailCount = 0;
                }
            }

            // --- ENEMY MOVEMENT ---
            for (int e = 0; e < ENEMY_COUNT; e++) enemies[e].move();

            // Enemy on trail kills player
            for (int e = 0; e < ENEMY_COUNT; e++) {
                int egx = (int)(enemies[e].xf / TS);
                int egy = (int)(enemies[e].yf / TS);
                if (egx >= 0 && egx < N && egy >= 0 && egy < M && grid[egy][egx] == 2) {
                    int owner = ownerGrid[egy][egx];
                    if (owner == 1) players[0].alive = 0;
                    else if (owner == 2) players[1].alive = 0;
                }
            }
        }

        // --- POWER-UPS & SHIELD ---
        for (int i = 0; i < MAX_POWER_ON_MAP; i++) {
            if (!powerMap[i].active) continue;
            for (int p = 0; p < (enableMultiplayer?2:1); p++) {
                if (!players[p].alive) continue;
                if (powerMap[i].gy == players[p].gy && powerMap[i].gx == players[p].gx) {
                    if (powerMap[i].type == PT_SHIELD) { 
                        players[p].shield = 1; 
                        players[p].shieldUntil = globalClock.getElapsedTime().asSeconds() + SHIELD_DURATION; 
                    }
                    else players[p].powerInv++;
                    powerMap[i].active = 0;
                }
            }
        }

        float curt = globalClock.getElapsedTime().asSeconds();
        for (int p = 0; p < (enableMultiplayer?2:1); p++) 
            if (players[p].shield && curt >= players[p].shieldUntil) 
                players[p].shield = 0;

        // --- DRAW ---
        window.clear(sf::Color(activeTheme.bgR, activeTheme.bgG, activeTheme.bgB));

        for (int r = 0; r < M; r++) for (int c = 0; c < N; c++) {
            if (grid[r][c] == 0) continue;
            if (grid[r][c] == 1) 
                sTile.setTextureRect(IntRect(0,0,TS,TS)), 
                sTile.setColor(sf::Color(activeTheme.tileR, activeTheme.tileG, activeTheme.tileB));
            else if (grid[r][c] == 2) 
                sTile.setTextureRect(IntRect(54,0,TS,TS)), 
                sTile.setColor(sf::Color(activeTheme.trailR, activeTheme.trailG, activeTheme.trailB));
            sTile.setPosition(c*TS, r*TS); 
            window.draw(sTile); 
            sTile.setColor(Color::White);
        }

        // draw players
        sTile.setTextureRect(IntRect(36,0,TS,TS));
        sTile.setColor(sf::Color(activeTheme.p1R, activeTheme.p1G, activeTheme.p1B)); 
        sTile.setPosition(players[0].gx*TS, players[0].gy*TS); 
        window.draw(sTile); 
        sTile.setColor(Color::White);
        
        if (enableMultiplayer) { 
            sTile.setColor(sf::Color(activeTheme.p2R, activeTheme.p2G, activeTheme.p2B)); 
            sTile.setPosition(players[1].gx*TS, players[1].gy*TS); 
            window.draw(sTile); 
            sTile.setColor(Color::White); 
        }

        // draw enemies
        for (int e = 0; e < ENEMY_COUNT; e++) {
            sEnemy.setPosition(enemies[e].xf, enemies[e].yf);
            if (enemies[e].frozen) 
                sEnemy.setColor(sf::Color((activeTheme.enemyR+255)/2,(activeTheme.enemyG+255)/2,(activeTheme.enemyB+255)/2));
            else 
                sEnemy.setColor(sf::Color(activeTheme.enemyR,activeTheme.enemyG,activeTheme.enemyB));
            window.draw(sEnemy);
        }
        sEnemy.setColor(Color::White);

        // draw power-ups
        for (int i = 0; i < MAX_POWER_ON_MAP; i++) {
            if (!powerMap[i].active) continue;
            int sx = (powerMap[i].type-1) * 24;
            sPower.setTextureRect(IntRect(sx,0,24,24));
            sPower.setPosition(powerMap[i].gx*TS+(TS-24)/2, powerMap[i].gy*TS+(TS-24)/2);
            window.draw(sPower);
        }
        
        window.display();

        // Check game over
        int aliveCount = 0;
        for (int p=0;p<(enableMultiplayer?2:1);p++) if (players[p].alive) aliveCount++;
        if (aliveCount == 0) { gameRunning = false; break; }
    }

    // --- Save scores & inventory
    if (username1) savePowerupInventory(username1, players[0].powerInv);
    if (enableMultiplayer && username2) savePowerupInventory(username2, players[1].powerInv);

    if (lbptr) {
        const char *u1 = username1 ? username1 : (players[0].username[0] ? players[0].username : "guest");
        if (players[0].score >= 0) lbptr->addScore(std::string(u1), players[0].score);

        if (enableMultiplayer) {
            const char *u2 = username2 ? username2 : (players[1].username[0] ? players[1].username : "guest");
            if (players[1].score >= 0) lbptr->addScore(std::string(u2), players[1].score);
        }
    } else {
        if (players[0].score >= 0) submitScoreFile(username1 ? username1 : (players[0].username[0] ? players[0].username : "guest"), players[0].score);
        if (enableMultiplayer && players[1].score >= 0) submitScoreFile(username2 ? username2 : (players[1].username[0] ? players[1].username : "guest"), players[1].score);
    }

    // ------------------- END GAME -------------------
    int finalScoreP1 = players[0].score;
    int finalScoreP2 = enableMultiplayer ? players[1].score : -1;

    if (username1) savePowerupInventory(username1, players[0].powerInv);
    if (enableMultiplayer && username2) savePowerupInventory(username2, players[1].powerInv);

    if (lbptr) {
        const char *u1 = username1 ? username1 : (players[0].username[0] ? players[0].username : "guest");
        if (finalScoreP1 >= 0) lbptr->addScore(std::string(u1), finalScoreP1);

        if (enableMultiplayer) {
            const char *u2 = username2 ? username2 : (players[1].username[0] ? players[1].username : "guest");
            if (finalScoreP2 >= 0) lbptr->addScore(std::string(u2), finalScoreP2);
        }
    } else {
        if (finalScoreP1 >= 0) submitScoreFile(username1 ? username1 : (players[0].username[0] ? players[0].username : "guest"), finalScoreP1);
        if (enableMultiplayer && finalScoreP2 >= 0) submitScoreFile(username2 ? username2 : (players[1].username[0] ? players[1].username : "guest"), finalScoreP2);
    }

    // ------------------- SHOW END MENU (Play Again / Main Menu / Quit) -------------------
    RectangleShape overlay(Vector2f(N*TS, M*TS));
    overlay.setFillColor(Color(0,0,0,180));

    RectangleShape panel(Vector2f(500, 300));
    panel.setFillColor(Color(30,30,40));
    panel.setOutlineThickness(3);
    panel.setOutlineColor(Color(80,80,120));
    panel.setPosition((N*TS - 500)/2, (M*TS - 300)/2);

    // Buttons
    RectangleShape btnPlay(Vector2f(200,45));
    RectangleShape btnMenu(Vector2f(200,45));
    RectangleShape btnQuit(Vector2f(200,45));

    float px = panel.getPosition().x + 150;
    float py = panel.getPosition().y + 180;

    btnPlay.setPosition(px, py);
    btnMenu.setPosition(px, py+55);
    btnQuit.setPosition(px, py+110);

    auto styleBtn = [&](RectangleShape& b){
        b.setFillColor(Color(60,60,90));
        b.setOutlineThickness(2);
        b.setOutlineColor(Color(100,100,150));
    };

    styleBtn(btnPlay);
    styleBtn(btnMenu);
    styleBtn(btnQuit);

    // Text
    Text tTitle("GAME OVER", uiFont, 40);
    tTitle.setFillColor(Color::White);
    tTitle.setPosition(panel.getPosition().x + 160, panel.getPosition().y + 20);

    char scoreText[200];
    sprintf(scoreText, "Player 1 Score: %d", finalScoreP1);
    Text tP1(scoreText, uiFont, 22);
    tP1.setFillColor(Color::White);
    tP1.setPosition(panel.getPosition().x + 140, panel.getPosition().y + 90);

    Text tP2("", uiFont, 22);
    if (enableMultiplayer) {
        char s2[100];
        sprintf(s2, "Player 2 Score: %d", finalScoreP2);
        tP2.setString(s2);
        tP2.setFillColor(Color::White);
        tP2.setPosition(panel.getPosition().x + 140, panel.getPosition().y + 120);
    }

    // Button labels
    Text lPlay("Play Again", uiFont, 20);
    Text lMenu("Main Menu", uiFont, 20);
    Text lQuit("Quit", uiFont, 20);

    auto setLabel = [&](Text &t, RectangleShape &b) {
        t.setPosition(b.getPosition().x + 35, b.getPosition().y + 10);
        t.setFillColor(Color::White);
    };
    setLabel(lPlay, btnPlay);
    setLabel(lMenu, btnMenu);
    setLabel(lQuit, btnQuit);

    bool endMenuOpen = true;
    int returnCode = finalScoreP1;

    while (endMenuOpen && window.isOpen())
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed) {
                window.close();
                endMenuOpen = false;
                break;
            }

            if (e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left)
            {
                Vector2f mp((float)e.mouseButton.x, (float)e.mouseButton.y);

                if (btnPlay.getGlobalBounds().contains(mp)) {
                    returnCode = 100;
                    endMenuOpen = false;
                    break;
                }

                if (btnMenu.getGlobalBounds().contains(mp)) {
                    returnCode = -99;
                    endMenuOpen = false;
                    break;
                }

                if (btnQuit.getGlobalBounds().contains(mp)) {
                    returnCode = -1;
                    endMenuOpen = false;
                    window.close();
                    break;
                }
            }
        }

        // Draw menu
        window.clear();
        window.draw(overlay);
        window.draw(panel);

        window.draw(tTitle);
        window.draw(tP1);
        if (enableMultiplayer) window.draw(tP2);

        window.draw(btnPlay);
        window.draw(btnMenu);
        window.draw(btnQuit);

        window.draw(lPlay);
        window.draw(lMenu);
        window.draw(lQuit);

        window.display();
    }
   
    if (savedState.saveID[0] != '\0')   // game was loaded from a save
{
    // Only delete save if user finished the game, NOT if they saved-and-quit
    if (returnCode != -1 && returnCode != -99)  
    {
        SaveGameManager sgm;
        sgm.deleteSave(savedState.saveID);
        std::cout << "✓ Save file removed (game completed)\n";
    }
}

    return returnCode;
}

// In your GameEngine.cpp file, UPDATE the runGame() function signature:

int GameEngine::runGame(const char *username1, const char *username2,
                        bool enableMultiplayer,
                        Leaderboard *lbptr, Matchmaking *mmptr,
                        Inventory *invptr, Themes *themesTree, int themeID,
                        int difficulty)  // <-- int instead of GameDifficulty enum!
{
    srand((unsigned)time(NULL));
    resetGridAndOwners();
    
    // ===== GET DIFFICULTY SETTINGS (using int) =====
    DifficultySettings diffSettings = DifficultySettings::getSettings(difficulty);
    cout << "\n🎮 Difficulty: " << diffSettings.name << endl;
    cout << "   Enemies: " << diffSettings.enemyCount << endl;
    cout << "   Speed: " << (int)(diffSettings.enemySpeedMultiplier * 100) << "%" << endl;

    // ===== GET THEME COLORS =====
    ThemeColors activeTheme;
    if (themesTree) {
        ThemeNode* themeNode = themesTree->searchTheme(themeID);
        if (themeNode) activeTheme = themeNode->colors;
    }

    // SFML Window
    RenderWindow window(VideoMode(N*TS, M*TS), "Xonix - DS Project");
    window.setFramerateLimit(60);

    Texture tTile, tGame, tEnemy, tPower;
    tTile.loadFromFile("images/tiles.png");
    tGame.loadFromFile("images/gameover.png");
    tEnemy.loadFromFile("images/enemy.png");
    tPower.loadFromFile("images/powerup.png");

    Sprite sTile(tTile), sGame(tGame), sEnemy(tEnemy), sPower(tPower);
    sEnemy.setOrigin(20,20);

    // Initialize enemies based on difficulty
    Enemy enemies[MAX_ENEMIES];
    int ENEMY_COUNT = diffSettings.enemyCount;  // Use from settings!
    
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].init();
        // Apply speed multiplier from difficulty
        enemies[i].vx *= diffSettings.enemySpeedMultiplier;
        enemies[i].vy *= diffSettings.enemySpeedMultiplier;
    }

    PowerOnMap powerMap[MAX_POWER_ON_MAP];
    for (int i = 0; i < MAX_POWER_ON_MAP; i++) powerMap[i] = PowerOnMap();
    float lastPowerSpawn = 0.0f;
    float POWER_SPAWN_INTERVAL = diffSettings.powerSpawnInterval;  // Use from settings!

    GamePlayer players[2];
    players[0].gx = 10; players[0].gy = 0; players[0].alive = 1;
    if (username1) { 
        std::strncpy(players[0].username, username1, 63); 
        players[0].powerInv = loadPowerupInventory(username1); 
    }

    if (enableMultiplayer) {
        players[1].gx = 12; players[1].gy = 0; players[1].alive = 1;
        if (username2) { 
            std::strncpy(players[1].username, username2, 63); 
            players[1].powerInv = loadPowerupInventory(username2); 
        }
    } else players[1].alive = 0;

    int rewardCounter[2] = {0, 0};
    int captureThreshold[2] = {10, 10};
    int highestPowerAward[2] = {0, 0};
    
    Clock globalClock, moveClock;
    float moveDelay = diffSettings.moveDelay;  // Use from settings!
    
    bool gameRunning = true;
    int enemiesFrozen = 0;
    float enemiesFrozenUntil = 0.0f;
    int playerFrozen[2] = {0,0};
    float playerFrozenUntil[2] = {0.0f, 0.0f};

    auto spawnPower = [&]() {
        int slot = -1;
        for (int i = 0; i < MAX_POWER_ON_MAP; i++) 
            if (!powerMap[i].active) { slot = i; break; }
        if (slot == -1) return;
        
        int tries = 0;
        while (tries++ < 300) {
            int gy = 1 + rand() % (M-2);
            int gx = 1 + rand() % (N-2);
            if (grid[gy][gx] == 0) {
                powerMap[slot].gy = gy;
                powerMap[slot].gx = gx;
                powerMap[slot].type = (rand()%3==0? PT_SHIELD : PT_FREEZE);
                powerMap[slot].active = 1;
                break;
            }
        }
    };

    Font uiFont;
    if (uiFont.loadFromFile("fonts/arial.ttf")) {}

    // Get previous best score for high score checking
    int previousBestScore = 0;
    if (lbptr && username1) {
        previousBestScore = lbptr->getPlayerScore(string(username1));
    }

    // ===== MAIN GAME LOOP ===== 
    while (window.isOpen()) {
        Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == Event::Closed) { 
                window.close(); 
                break; 
            }
            if (ev.type == Event::KeyPressed) {
                if (ev.key.code == Keyboard::Escape) 
                    gameRunning = false;
                
                // Pause menu (P key)
                if (ev.key.code == Keyboard::P) {
                    int pauseChoice = showPauseMenu(window, uiFont);
                    if (pauseChoice == 0) {
                        moveClock.restart();
                    }
                    else if (pauseChoice == 1) {
                        SaveGameManager sgm;
                        GameState saveState;
                        string saveID = sgm.generateSaveID(username1);
                        captureGameState(saveState, username1, username2, enableMultiplayer,
                                        grid, ownerGrid, enemies, ENEMY_COUNT, powerMap,
                                        players, rewardCounter, captureThreshold, highestPowerAward,
                                        enemiesFrozen, enemiesFrozenUntil, playerFrozen, playerFrozenUntil,
                                        lastPowerSpawn, globalClock.getElapsedTime().asSeconds(),
                                        saveID.c_str());
                        if (sgm.saveGame(saveState)) {
                            cout << "\n✓ Game saved! ID: " << saveID << "\n";
                        }
                        moveClock.restart();
                    }
                    else if (pauseChoice == 2) {
                        gameRunning = false;
                        break;
                    }
                    else if (pauseChoice == 3) {
                        SaveGameManager sgm;
                        GameState saveState;
                        string saveID = sgm.generateSaveID(username1);
                        captureGameState(saveState, username1, username2, enableMultiplayer,
                                        grid, ownerGrid, enemies, ENEMY_COUNT, powerMap,
                                        players, rewardCounter, captureThreshold, highestPowerAward,
                                        enemiesFrozen, enemiesFrozenUntil, playerFrozen, playerFrozenUntil,
                                        lastPowerSpawn, globalClock.getElapsedTime().asSeconds(),
                                        saveID.c_str());
                        if (sgm.saveGame(saveState)) {
                            cout << "\n✓ Game saved! ID: " << saveID << "\n";
                        }
                        gameRunning = false;
                        break;
                    }
                }
                
                // Power-up usage
                if (ev.key.code == Keyboard::Space && players[0].powerInv > 0) {
                    players[0].powerInv--;
                    enemiesFrozen = 1;
                    enemiesFrozenUntil = globalClock.getElapsedTime().asSeconds() + POWER_FREEZE_DURATION;
                    for (int e = 0; e < ENEMY_COUNT; e++) enemies[e].frozen = 1;
                    if (enableMultiplayer) {
                        playerFrozen[1] = 1;
                        playerFrozenUntil[1] = globalClock.getElapsedTime().asSeconds() + POWER_FREEZE_DURATION;
                    }
                }
                if (enableMultiplayer && ev.key.code == Keyboard::Enter && players[1].powerInv > 0) {
                    players[1].powerInv--;
                    enemiesFrozen = 1;
                    enemiesFrozenUntil = globalClock.getElapsedTime().asSeconds() + POWER_FREEZE_DURATION;
                    for (int e = 0; e < ENEMY_COUNT; e++) enemies[e].frozen = 1;
                    playerFrozen[0] = 1;
                    playerFrozenUntil[0] = globalClock.getElapsedTime().asSeconds() + POWER_FREEZE_DURATION;
                }
            }
        }

        float now = globalClock.getElapsedTime().asSeconds();
        if (now - lastPowerSpawn >= POWER_SPAWN_INTERVAL) {
            spawnPower();
            lastPowerSpawn = now;
        }

        if (enemiesFrozen && now >= enemiesFrozenUntil) {
            enemiesFrozen = 0;
            for (int e = 0; e < ENEMY_COUNT; e++) enemies[e].frozen = 0;
        }
        for (int p = 0; p < 2; p++)
            if (playerFrozen[p] && now >= playerFrozenUntil[p])
                playerFrozen[p] = 0;

        // INPUT HANDLING
        if (!playerFrozen[0]) {
            if (Keyboard::isKeyPressed(Keyboard::Left))  { players[0].dx = -1; players[0].dy = 0; }
            if (Keyboard::isKeyPressed(Keyboard::Right)) { players[0].dx = 1;  players[0].dy = 0; }
            if (Keyboard::isKeyPressed(Keyboard::Up))    { players[0].dx = 0;  players[0].dy = -1; }
            if (Keyboard::isKeyPressed(Keyboard::Down))  { players[0].dx = 0;  players[0].dy = 1; }
        }
        if (enableMultiplayer && !playerFrozen[1]) {
            if (Keyboard::isKeyPressed(Keyboard::Q)) { players[1].dx = 0;  players[1].dy = -1; }
            if (Keyboard::isKeyPressed(Keyboard::G)) { players[1].dx = 1;  players[1].dy = 0; }
            if (Keyboard::isKeyPressed(Keyboard::A)) { players[1].dx = -1; players[1].dy = 0; }
            if (Keyboard::isKeyPressed(Keyboard::X)) { players[1].dx = 0;  players[1].dy = 1; }
        }

        // MOVEMENT TICK (your existing movement code - use ENEMY_COUNT variable!)
        // --- MOVEMENT TICK ---
if (moveClock.getElapsedTime().asSeconds() >= moveDelay && gameRunning) {
    moveClock.restart();
    int playerCount = enableMultiplayer ? 2 : 1;

    // Store previous positions for collision detection
    int prevGX[2] = { players[0].gx, players[1].gx };
    int prevGY[2] = { players[0].gy, players[1].gy };

    for (int p = 0; p < playerCount; p++) {
        if (!players[p].alive) continue;

        int nx = players[p].gx + players[p].dx;
        int ny = players[p].gy + players[p].dy;

        // Clamp inside grid
        if (nx < 0) nx = 0; if (nx > N-1) nx = N-1;
        if (ny < 0) ny = 0; if (ny > M-1) ny = M-1;

        // --- Collision & Trail ---
        if (enableMultiplayer && players[1-p].alive) {
            bool otherConstructing = grid[players[1-p].gy][players[1-p].gx] == 2;
            bool selfConstructing = grid[players[p].gy][players[p].gx] == 2 || (nx != players[p].gx || ny != players[p].gy);

            if (nx == players[1-p].gx && ny == players[1-p].gy) {
                if (selfConstructing && otherConstructing) { players[p].alive = 0; players[1-p].alive = 0; }
                else if (selfConstructing) players[p].alive = 0;
                else if (otherConstructing) players[1-p].alive = 0;
            }
        }
        if (!players[p].alive) continue;

        if (grid[ny][nx] == 2 && players[p].shield == 0) {
            int owner = ownerGrid[ny][nx];
            if (owner == 1) players[0].alive = 0;
            else if (owner == 2) players[1].alive = 0;
        } else {
            if (grid[ny][nx] == 0) { grid[ny][nx] = 2; ownerGrid[ny][nx] = p+1; players[p].trailCount++; }
            players[p].gx = nx; players[p].gy = ny;
        }

        // --- Finalize stroke ---
        if (grid[players[p].gy][players[p].gx] == 1 && players[p].trailCount > 0) {
            int pre = countOnes();
            for (int e = 0; e < ENEMY_COUNT; e++) {
                int egx = (int)(enemies[e].xf / TS);
                int egy = (int)(enemies[e].yf / TS);
                if (egx >= 0 && egx < N && egy >= 0 && egy < M) floodMarkIterative(egy, egx);
            }
            finalizeFloodAndTrails();
            for (int r = 0; r < M; r++) for (int c = 0; c < N; c++) if (grid[r][c] == 1) ownerGrid[r][c] = 0;

            int post = countOnes();
            int areaCaptured = post - pre; if (areaCaptured < 0) areaCaptured = 0;
            int totalCaptured = players[p].trailCount + areaCaptured; if (totalCaptured < 0) totalCaptured = 0;
            int gained = totalCaptured;

            if (rewardCounter[p] >= 5) {
                if (totalCaptured > 5) { gained *= 4; rewardCounter[p]++; }
            } else {
                if (totalCaptured > captureThreshold[p]) { gained *= 2; rewardCounter[p]++; if (rewardCounter[p] >= 3) captureThreshold[p] = 5; }
            }

            players[p].score += gained;

            if (players[p].score >= 50 && highestPowerAward[p] < 50) { players[p].powerInv++; highestPowerAward[p] = 50; }
            if (players[p].score >= 70 && highestPowerAward[p] < 70) { players[p].powerInv++; highestPowerAward[p] = 70; }
            if (players[p].score >= 100 && highestPowerAward[p] < 100) { players[p].powerInv++; highestPowerAward[p] = 100; }
            if (players[p].score >= 130 && highestPowerAward[p] < 130) { players[p].powerInv++; highestPowerAward[p] = 130; }
            if (players[p].score > 130) {
                int extra = (players[p].score - 130) / 30;
                int awarded = (highestPowerAward[p] > 130) ? ((highestPowerAward[p]-130)/30) : 0;
                while (awarded < extra) { players[p].powerInv++; awarded++; highestPowerAward[p] = 130 + awarded*30; }
            }
            players[p].trailCount = 0;
        }
    }

    // --- ENEMY MOVEMENT ---
    for (int e = 0; e < ENEMY_COUNT; e++) enemies[e].move();

    // Enemy on trail kills player
    for (int e = 0; e < ENEMY_COUNT; e++) {
        int egx = (int)(enemies[e].xf / TS);
        int egy = (int)(enemies[e].yf / TS);
        if (egx >= 0 && egx < N && egy >= 0 && egy < M && grid[egy][egx] == 2) {
            int owner = ownerGrid[egy][egx];
            if (owner == 1) players[0].alive = 0;
            else if (owner == 2) players[1].alive = 0;
        }
    }
}
        // --- POWER-UPS & SHIELD ---
for (int i = 0; i < MAX_POWER_ON_MAP; i++) {
    if (!powerMap[i].active) continue;
    for (int p = 0; p < (enableMultiplayer?2:1); p++) {
        if (!players[p].alive) continue;
        if (powerMap[i].gy == players[p].gy && powerMap[i].gx == players[p].gx) {
            if (powerMap[i].type == PT_SHIELD) { players[p].shield = 1; players[p].shieldUntil = globalClock.getElapsedTime().asSeconds() + SHIELD_DURATION; }
            else players[p].powerInv++;
            powerMap[i].active = 0;
        }
    }
}

float curt = globalClock.getElapsedTime().asSeconds();
for (int p = 0; p < (enableMultiplayer?2:1); p++) if (players[p].shield && curt >= players[p].shieldUntil) players[p].shield = 0;

// --- DRAW ---
window.clear(sf::Color(activeTheme.bgR, activeTheme.bgG, activeTheme.bgB));

for (int r = 0; r < M; r++) for (int c = 0; c < N; c++) {
    if (grid[r][c] == 0) continue;
    if (grid[r][c] == 1) sTile.setTextureRect(IntRect(0,0,TS,TS)), sTile.setColor(sf::Color(activeTheme.tileR, activeTheme.tileG, activeTheme.tileB));
    else if (grid[r][c] == 2) sTile.setTextureRect(IntRect(54,0,TS,TS)), sTile.setColor(sf::Color(activeTheme.trailR, activeTheme.trailG, activeTheme.trailB));
    sTile.setPosition(c*TS, r*TS); window.draw(sTile); sTile.setColor(Color::White);
}

// draw players
sTile.setTextureRect(IntRect(36,0,TS,TS));
sTile.setColor(sf::Color(activeTheme.p1R, activeTheme.p1G, activeTheme.p1B)); sTile.setPosition(players[0].gx*TS, players[0].gy*TS); window.draw(sTile); sTile.setColor(Color::White);
if (enableMultiplayer) { sTile.setColor(sf::Color(activeTheme.p2R, activeTheme.p2G, activeTheme.p2B)); sTile.setPosition(players[1].gx*TS, players[1].gy*TS); window.draw(sTile); sTile.setColor(Color::White); }

// draw enemies
for (int e = 0; e < ENEMY_COUNT; e++) {
    sEnemy.setPosition(enemies[e].xf, enemies[e].yf);
    if (enemies[e].frozen) sEnemy.setColor(sf::Color((activeTheme.enemyR+255)/2,(activeTheme.enemyG+255)/2,(activeTheme.enemyB+255)/2));
    else sEnemy.setColor(sf::Color(activeTheme.enemyR,activeTheme.enemyG,activeTheme.enemyB));
    window.draw(sEnemy);
}

// draw power-ups
for (int i = 0; i < MAX_POWER_ON_MAP; i++) {
    if (!powerMap[i].active) continue;
    int sx = (powerMap[i].type-1) * 24;
    sPower.setTextureRect(IntRect(sx,0,24,24));
    sPower.setPosition(powerMap[i].gx*TS+(TS-24)/2, powerMap[i].gy*TS+(TS-24)/2);
    window.draw(sPower);
}

window.display();
        // Check game over
        int aliveCount = 0;
        for (int p = 0; p < (enableMultiplayer?2:1); p++)
            if (players[p].alive) aliveCount++;
        if (aliveCount == 0) {
            gameRunning = false;
            break;
        }
    }

    // Save scores
    int finalScoreP1 = players[0].score;
    int finalScoreP2 = enableMultiplayer ? players[1].score : -1;

    if (username1) savePowerupInventory(username1, players[0].powerInv);
    if (enableMultiplayer && username2) savePowerupInventory(username2, players[1].powerInv);

    if (lbptr) {
        const char *u1 = username1 ? username1 : "guest";
        if (finalScoreP1 >= 0) lbptr->addScore(std::string(u1), finalScoreP1);

        if (enableMultiplayer) {
            const char *u2 = username2 ? username2 : "guest2";
            if (finalScoreP2 >= 0) lbptr->addScore(std::string(u2), finalScoreP2);
        }
    }

    // ===== SHOW ENHANCED END MENU WITH HIGH SCORE DETECTION =====
    int returnCode = showEndGameMenu(window, uiFont, 
                                     finalScoreP1, finalScoreP2,
                                     username1, username2,
                                     enableMultiplayer,
                                     lbptr,
                                     previousBestScore);

    return returnCode;
}