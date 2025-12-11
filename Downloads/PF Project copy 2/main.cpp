#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <ctime>
#include <sstream>
#include <iomanip>

using namespace sf;
using namespace std;

const int SCREEN_X = 1024;
const int SCREEN_Y = 768;
const int CELL_SIZE = 64;
const int MAP_HEIGHT = 14;
const int MAP_WIDTH = 18;
const int MAX_ENEMIES = 20;

// Enemy types
enum EnemyType { GHOST = 0, SKELETON = 1 };

// Enemy structure
struct Enemy {
    float x, y;
    float width, height;
    float speed;
    float vy;
    int dir;
    bool onGround;
    bool isCaptured;
    float suctionProgress;
    EnemyType type;
    Texture tex;
    Sprite spr;
};

int currentLevel = 1;
int currentWave = 0;
int maxWaves = 4;
int unlockedLevels = 1;  // Tracks how many levels are unlocked
const int TOTAL_LEVELS = 5;  // Total levels in game
bool levelCompleted[6] = {false}; // Track completion status (index 0 unused, 1-5 for levels)

// Function prototypes
void displayLevel(RenderWindow& window, char** map, Sprite& bgSprite, Sprite& blockSprite, 
                  Texture& platformTex, Texture& wallLeftTex, Texture& wallRightTex, 
                  Texture& centerTex, Texture& slopeTex);
void playerGravity(char** map, float& player_y, float& velocityY, bool& onGround, 
                   float player_x, int playerHeight, int playerWidth);
void handlePlayerInput(char** map, float& player_x, float& player_y, float& velocityY, 
                       bool& onGround, int& facing, int playerHeight, int playerWidth, 
                       float& vx, float speed);
bool isSolidTile(char tile);
bool isOnSlope(char** map, float player_x, float player_y, int playerHeight, int playerWidth);

void updateEnemy(Enemy& enemy, char** map);
void drawEnemy(RenderWindow& window, Enemy& enemy);
void handleSuction(bool suctionActive, int vacuumDir, float player_x, float player_y, 
                   int playerWidth, int playerHeight, Enemy* enemies, int enemyCount, 
                   int& inventoryCount, int maxCapacity, int& score, int& comboStreak, 
                   float& comboTimer, bool onGround, float suctionRange, float suctionSpeed, char** map);
void drawRainbowBeam(RenderWindow& window, bool suctionActive, int vacuumDir, 
                     float player_x, float player_y, int playerWidth, int playerHeight, 
                     float suctionRange, float& suctionTimer);
FloatRect getSuctionHitbox(int vacuumDir, float player_x, float player_y, 
                           int playerWidth, int playerHeight, float suctionRange);
void spawnEnemies(Enemy* enemies, int& enemyCount);
void drawUI(RenderWindow& window, Font& font, int lives, int score, Clock& clock, float levelStartTime);
bool checkLevelClear(Enemy* enemies, int enemyCount);
void drawPauseMenu(RenderWindow& window, Font& font, int selectedButton);
void drawGameOverMenu(RenderWindow& window, Font& font, int gameOverSelection);
void spawnEnemies(Enemy* enemies, int& enemyCount);
void spawnWave1Ghosts(Enemy* enemies, int& enemyCount);
void spawnWave2Skeletons(Enemy* enemies, int& enemyCount);
void spawnWave3Chelnov(Enemy* enemies, int& enemyCount, char** map);    
void spawnWave4Invisible(Enemy* enemies, int& enemyCount, char** map);  
void loadLevel1(char** map);
void loadLevel2(char** map);
int showLevelSelectScreen(RenderWindow& window, Font& font, int unlockedLevels);

sf::Music bgMusic;


int showLevelSelectScreen(RenderWindow& window, Font& font, int unlockedLevels) {
    int selectedLevel = 1;
    int hoveredLevel = -1;
    
    while (window.isOpen()) {
        Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == Event::Closed) {
                window.close();
                return -1;
            }
            
            if (ev.type == Event::KeyPressed && ev.key.code == Keyboard::Escape) {
                return -1;  // Back to menu or quit
            }
            
            if (ev.type == Event::MouseButtonReleased && ev.mouseButton.button == Mouse::Left) {
                Vector2f clickPos(ev.mouseButton.x, ev.mouseButton.y);
                
                // Check which level was clicked
                for (int i = 1; i <= TOTAL_LEVELS; i++) {
                    float x = 100 + ((i - 1) % 3) * 300;
                    float y = 200 + ((i - 1) / 3) * 250;
                    FloatRect levelBox(x, y, 250, 200);
                    
                    if (levelBox.contains(clickPos) && i <= unlockedLevels) {
                        return i;  // Selected level
                    }
                }
            }
        }
        
        // Mouse hover detection
        Vector2i mousePos = Mouse::getPosition(window);
        Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
        hoveredLevel = -1;
        
        for (int i = 1; i <= TOTAL_LEVELS; i++) {
            float x = 100 + ((i - 1) % 3) * 300;
            float y = 200 + ((i - 1) / 3) * 250;
            FloatRect levelBox(x, y, 250, 200);
            
            if (levelBox.contains(mousePosF) && i <= unlockedLevels) {
                hoveredLevel = i;
            }
        }
        
        // RENDER
        window.clear(Color(20, 20, 40));
        
        // Title
        Text title;
        title.setFont(font);
        title.setString("SELECT LEVEL");
        title.setCharacterSize(60);
        title.setFillColor(Color::White);
        title.setPosition(SCREEN_X / 2 - 180, 50);
        window.draw(title);
        
        // Draw level boxes in a grid (3 columns)
        for (int i = 1; i <= TOTAL_LEVELS; i++) {
            float x = 100 + ((i - 1) % 3) * 300;
            float y = 200 + ((i - 1) / 3) * 250;
            
            RectangleShape levelBox(Vector2f(250, 200));
            levelBox.setPosition(x, y);
            
            bool isUnlocked = (i <= unlockedLevels);
            bool isHovered = (hoveredLevel == i);
            bool isCompleted = levelCompleted[i];
            
            // Box styling
            if (isUnlocked) {
                if (isCompleted) {
                    levelBox.setFillColor(Color(50, 150, 50, 100));  // Green for completed
                    levelBox.setOutlineColor(isHovered ? Color::Yellow : Color::Green);
                } else {
                    levelBox.setFillColor(Color(50, 50, 100, 100));  // Blue for available
                    levelBox.setOutlineColor(isHovered ? Color::Yellow : Color::White);
                }
                levelBox.setOutlineThickness(isHovered ? 5 : 3);
            } else {
                levelBox.setFillColor(Color(40, 40, 40, 150));  // Dark gray for locked
                levelBox.setOutlineColor(Color(80, 80, 80));
                levelBox.setOutlineThickness(2);
            }
            
            window.draw(levelBox);
            
            // Level number
            Text levelNum;
            levelNum.setFont(font);
            levelNum.setString(to_string(i));
            levelNum.setCharacterSize(80);
            levelNum.setFillColor(isUnlocked ? Color::White : Color(100, 100, 100));
            levelNum.setPosition(x + 100, y + 30);
            window.draw(levelNum);
            
            // Lock icon or status text
            Text status;
            status.setFont(font);
            status.setCharacterSize(24);
            
            if (!isUnlocked) {
                status.setString("LOCKED");
                status.setFillColor(Color(150, 150, 150));
            } else if (isCompleted) {
                status.setString("CLEARED!");
                status.setFillColor(Color::Green);
            } else {
                status.setString("AVAILABLE");
                status.setFillColor(Color::Cyan);
            }
            
            status.setPosition(x + 60, y + 140);
            window.draw(status);
        }
        
        // Instructions
        Text instructions;
        instructions.setFont(font);
        instructions.setString("Click a level to start | ESC to quit");
        instructions.setCharacterSize(20);
        instructions.setFillColor(Color(200, 200, 200));
        instructions.setPosition(SCREEN_X / 2 - 200, SCREEN_Y - 50);
        window.draw(instructions);
        
        window.display();
    }
    
    return -1;
}
void releaseEnemiesAsProjectiles(Enemy* enemies, int& enemyCount, int& inventoryCount, 
                                  float player_x, float player_y, int facing, int& score) {
    if (inventoryCount == 0) return;
    
    // Find captured enemies and convert them to projectiles
    int released = 0;
    for (int i = 0; i < enemyCount && released < inventoryCount; i++) {
        if (enemies[i].isCaptured) {
            // Release as projectile
            enemies[i].isCaptured = false;
            enemies[i].x = player_x;
            enemies[i].y = player_y;
            enemies[i].dir = facing;
            enemies[i].speed = 8.0f;  // Fast projectile speed
            enemies[i].suctionProgress = -100.0f;  // Mark as projectile (negative value)
            released++;
        }
    }
    
    inventoryCount = 0;  // Clear inventory
}

const int MAX_LEADERBOARD_ENTRIES = 100;

struct ScoreEntry {
    std::string name;
    int score;
};

ScoreEntry leaderboardEntries[MAX_LEADERBOARD_ENTRIES];
int leaderboardCount = 0;

// Load all entries from leaderboard.txt (if missing, it's fine)
void loadLeaderboard() {
    leaderboardCount = 0;
    std::ifstream file("leaderboard.txt");
    if (!file.is_open()) return;

    while (leaderboardCount < MAX_LEADERBOARD_ENTRIES &&
           (file >> leaderboardEntries[leaderboardCount].name
                 >> leaderboardEntries[leaderboardCount].score)) {
        leaderboardCount++;
    }

    // Sort descending by score (simple selection sort, no vectors)
    for (int i = 0; i < leaderboardCount - 1; i++) {
        int best = i;
        for (int j = i + 1; j < leaderboardCount; j++) {
            if (leaderboardEntries[j].score > leaderboardEntries[best].score)
                best = j;
        }
        if (best != i) {
            ScoreEntry tmp = leaderboardEntries[i];
            leaderboardEntries[i] = leaderboardEntries[best];
            leaderboardEntries[best] = tmp;
        }
    }
}

// Save one score using next automatic name: Player1, Player2, ...
void saveScore(int score) {
    // Load existing to know next id and to keep file consistent
    loadLeaderboard();

    int nextId = leaderboardCount + 1;   // if file has 3 entries => next is Player4
    std::string playerName = "Player" + std::to_string(nextId);

    std::ofstream file("leaderboard.txt", std::ios::app);
    if (!file.is_open()) return;

    file << playerName << " " << score << "\n";
}

// Show a simple leaderboard screen (ESC returns to caller)
void showLeaderboardScreen(sf::RenderWindow& window, sf::Font& font) {
    loadLeaderboard();

    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) {
                window.close();
                return;
            }

            if (ev.type == sf::Event::KeyPressed &&
                ev.key.code == sf::Keyboard::L)
            {
                return;    // go back
            }
        }

        window.clear(sf::Color(15, 15, 30));

        // Background panel
        sf::RectangleShape panel;
        panel.setSize(sf::Vector2f(600, 600));
        panel.setFillColor(sf::Color(0, 0, 0, 150));
        panel.setPosition(SCREEN_X/2 - 300, 80);
        window.draw(panel);

        // Title
        sf::Text title("LEADERBOARD", font, 60);
        title.setFillColor(sf::Color::White);
        title.setPosition(SCREEN_X/2 - 220, 90);
        window.draw(title);

        // Column headers
        sf::Text colRank("#", font, 26);
        sf::Text colName("PLAYER", font, 26);
        sf::Text colScore("SCORE", font, 26);

        colRank.setPosition(SCREEN_X/2 - 250, 180);
        colName.setPosition(SCREEN_X/2 - 150, 180);
        colScore.setPosition(SCREEN_X/2 + 120, 180);

        colRank.setFillColor(sf::Color::Yellow);
        colName.setFillColor(sf::Color::Yellow);
        colScore.setFillColor(sf::Color::Yellow);

        window.draw(colRank);
        window.draw(colName);
        window.draw(colScore);

        // Draw entries
        for (int i = 0; i < leaderboardCount && i < 10; i++) {
            float y = 220 + i * 45;

            sf::Text rank(std::to_string(i+1), font, 26);
            sf::Text name(leaderboardEntries[i].name, font, 26);
            sf::Text score(std::to_string(leaderboardEntries[i].score), font, 26);

            // Highlight #1 in gold
            if (i == 0) {
                rank.setFillColor(sf::Color(255, 215, 0));
                name.setFillColor(sf::Color(255, 215, 0));
                score.setFillColor(sf::Color(255, 215, 0));
            } else {
                rank.setFillColor(sf::Color::White);
                name.setFillColor(sf::Color::White);
                score.setFillColor(sf::Color::White);
            }

            rank.setPosition(SCREEN_X/2 - 250, y);
            name.setPosition(SCREEN_X/2 - 150, y);
            score.setPosition(SCREEN_X/2 + 120, y);

            window.draw(rank);
            window.draw(name);
            window.draw(score);
        }

        // Bottom text
        sf::Text hint("Press ESC to return", font, 22);
        hint.setFillColor(sf::Color(200, 200, 200));
        hint.setPosition(SCREEN_X/2 - 120, SCREEN_Y - 60);
        window.draw(hint);

        window.display();
    }
}

// =================== END LEADERBOARD ===================


int main() {
    srand(static_cast<unsigned>(time(0)));
    
    RenderWindow window(VideoMode(SCREEN_X, SCREEN_Y), "Tumble-POP");
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);
    
    // Load font
    Font font;
    if (!font.loadFromFile("Data/arial.ttf")) {
        cout << "Warning: Could not load font" << endl;
    }

// ADD THIS LEVEL SELECTION:
int selectedLevel = showLevelSelectScreen(window, font, unlockedLevels);
if (selectedLevel == -1) {
    return 0;  // User quit
}
currentLevel = selectedLevel;

    Text yellowAbilities;
yellowAbilities.setFont(font);
yellowAbilities.setCharacterSize(28);
yellowAbilities.setFillColor(Color::White);
yellowAbilities.setString("Speed: ★★★\nRange: ★★★★\nPower: ★★★★");

Text greenAbilities;
greenAbilities.setFont(font);
greenAbilities.setCharacterSize(28);
greenAbilities.setFillColor(Color::White);
greenAbilities.setString("Speed: ★★★★★\nRange: ★★★\nPower: ★★★★");

    // CHARACTER SELECT SCREEN
    Texture yellowTex, greenTex;
    yellowTex.loadFromFile("Data/yellow.png");
    greenTex.loadFromFile("Data/green.png");
    
    Sprite yellowPortrait, greenPortrait;
    yellowPortrait.setTexture(yellowTex);
    yellowPortrait.setScale(3.5f, 3.5f);
    yellowPortrait.setPosition(150, 180);
    
    greenPortrait.setTexture(greenTex);
    greenPortrait.setScale(3.5f, 3.5f);
    greenPortrait.setPosition(650, 180);
    
    int selectedCharacter = -1;
    int hoveredChar = -1;

    // Character selection loop
    window.setView(window.getDefaultView());

    while (window.isOpen() && selectedCharacter == -1) {
        Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == Event::Closed) {
                window.close();
                return 0;
            }
            
            if (ev.type == Event::MouseButtonReleased && ev.mouseButton.button == Mouse::Left) {
                Vector2f clickPos(ev.mouseButton.x, ev.mouseButton.y);
                FloatRect yellowBox(100, 150, 350, 600);
                FloatRect greenBox(600, 150, 350, 600);
                
                if (yellowBox.contains(clickPos)) selectedCharacter = 0;
                if (greenBox.contains(clickPos)) selectedCharacter = 1;
            }
        }
        
        Vector2i mousePos = Mouse::getPosition(window);
        Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
        
        FloatRect yellowBox(100, 150, 350, 600);
        FloatRect greenBox(600, 150, 350, 600);

        
        hoveredChar = -1;
        if (yellowBox.contains(mousePosF)) hoveredChar = 0;
        if (greenBox.contains(mousePosF)) hoveredChar = 1;
        
        window.clear(Color::Black);
        
        // Draw title
        Text title;
        title.setFont(font);
        title.setString("SELECT CHARACTER");
        title.setCharacterSize(56);
        title.setFillColor(Color::White);
        title.setPosition(300, 50);
        window.draw(title);
        
        // Draw portraits
        window.draw(yellowPortrait);
        window.draw(greenPortrait);
        
        // Draw names
        Text yellowName, greenName;
        yellowName.setFont(font);
        yellowName.setString("YELLOW");
        yellowName.setCharacterSize(32);
        yellowName.setFillColor(hoveredChar == 0 ? Color::Yellow : Color(255, 255, 0, 200));
        yellowName.setPosition(170, 380);
        window.draw(yellowName);
        
        greenName.setFont(font);
        greenName.setString("GREEN");
        greenName.setCharacterSize(32);
        greenName.setFillColor(hoveredChar == 1 ? Color::Green : Color(0, 255, 0, 200));
        greenName.setPosition(680, 380);
        window.draw(greenName);

        
        // Draw hover boxes
        RectangleShape yBox(Vector2f(350, 600)), gBox(Vector2f(350, 600));
        yBox.setPosition(100, 150);
        gBox.setPosition(600, 150);
        yBox.setFillColor(hoveredChar == 0 ? Color(255, 255, 0, 30) : Color::Transparent);
        gBox.setFillColor(hoveredChar == 1 ? Color(0, 255, 0, 30) : Color::Transparent);
        yBox.setOutlineColor(hoveredChar == 0 ? Color::Yellow : Color(255, 255, 255, 200));
        gBox.setOutlineColor(hoveredChar == 1 ? Color::Green : Color(255, 255, 255, 200));
        yBox.setOutlineThickness(hoveredChar == 0 ? 5 : 3);
        gBox.setOutlineThickness(hoveredChar == 1 ? 5 : 3);
        window.draw(yBox);
        window.draw(gBox);
        
        window.display();
    }
    
    if (selectedCharacter == -1) return 0;
    
    // GAME SETUP
    float speed = (selectedCharacter == 0) ? 2.6f : 3.6f;
    float suctionRange = (selectedCharacter == 0) ? 160.f * 1.15f : 160.f;
    float suctionSpeed = (selectedCharacter == 0) ? 3.0f * 1.1f : 3.0f;
    
    // Load textures
    Texture bgTex, platformTex, wallLeftTex, wallRightTex, centerTex, slopeTex;
    Texture playerTex;
    
    bgTex.loadFromFile("Data/bg.png");
    platformTex.loadFromFile("Data/blocks/block1.png");
    wallLeftTex.loadFromFile("Data/blocks/block1.png");
    wallRightTex.loadFromFile("Data/blocks/block1.png");
    centerTex.loadFromFile("Data/blocks/block1.png");
    slopeTex.loadFromFile("Data/blocks/slope.png");
    
    if (selectedCharacter == 0) {
        playerTex.loadFromFile("Data/yellow.png");
    } else {
        playerTex.loadFromFile("Data/green.png");
    }
    
    Sprite bgSprite, blockSprite, playerSprite;
    bgSprite.setTexture(bgTex);
    blockSprite.setTexture(platformTex);
    playerSprite.setTexture(playerTex);
    playerSprite.setScale(3.f, 3.f);
    
    // Create level map
    char** map = new char*[MAP_HEIGHT];
    for (int i = 0; i < MAP_HEIGHT; i++) {
        map[i] = new char[MAP_WIDTH];
        for (int j = 0; j < MAP_WIDTH; j++)
            map[i][j] = '.';
    }
    
    // Load Levels
    if (currentLevel == 1) {
    loadLevel1(map);
} else if (currentLevel == 2) {
    loadLevel2(map);
}

    // Player variables
    float player_x = 80.f;
    float player_y = 128.f;
    float velocityY = 0;
    float vx = 0;
    bool onGround = false;
    int facing = 1;
    int playerWidth = 48;
    int playerHeight = 56;
float playerRotation = 0.f;
bool onSlope = false;
    
    const float jumpStrength = -18.f;
    const float gravity = 1.0f;
    const float terminalVelocity = 20.f;
    
    // Vacuum variables
    bool suctionActive = false;
    int vacuumDir = 1;
    float suctionTimer = 0;
    
    // Inventory & score
    int inventoryCount = 0;
    int maxCapacity = 3;
    int score = 0;
    int comboStreak = 0;
    float comboTimer = 0;
    
    // Game state
    int lives = 3;
    bool gameOver = false;
    bool isPaused = false;
    int selectedButton = 0;
    int gameOverSelection = 0;
    bool pKeyPressed = false;
    float levelStartTime = 0;
    
    // Invulnerability
    bool invulnerable = false;
    float invulnTimer = 0;
    
    // Enemies
    Enemy enemies[MAX_ENEMIES];
    int enemyCount = 0;
    spawnEnemies(enemies, enemyCount);

bool waveCleared = false;
    
    Clock clock;
    Clock gameClock;
    levelStartTime = gameClock.getElapsedTime().asSeconds();
    
    window.setView(window.getDefaultView());
if (!bgMusic.openFromFile("Data/mus.ogg"))
{
    std::cout << "Failed to load music!\n";
}
else
{
    bgMusic.setLoop(true);      // play forever
    bgMusic.setVolume(50.f);    // 0–100
    bgMusic.play();
}

    // Main game loop
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        
        // Events
        Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == Event::Closed) window.close();

            if (Keyboard::isKeyPressed(Keyboard::I)) {
                loadLevel2(map);
                currentWave = 0;
                spawnWave1Ghosts(enemies, enemyCount);
}
        if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::L) {
                showLeaderboardScreen(window, font);
}

        }
        
        if (Keyboard::isKeyPressed(Keyboard::Escape)) window.close();
        
        // Pause toggle
        if (Keyboard::isKeyPressed(Keyboard::P)) {
            if (!pKeyPressed) {
                isPaused = !isPaused;
                pKeyPressed = true;
                if (!isPaused) clock.restart();
            }
        } else {
            pKeyPressed = false;
        }
        
        // Check if player is on slope
onSlope = isOnSlope(map, player_x, player_y, playerHeight, playerWidth);

// Handle slope physics
if (onSlope) {
    // Rotate player on slope
    playerRotation = -30.f;  // Tilt player (adjust angle as needed)
    
    // Slide down the slope
    float slideSpeed = 1.5f;
    float slideX = slideSpeed;
    float slideY = slideSpeed * 0.5f;  // Diagonal slide
    
    // Apply sliding movement
    player_x += slideX;
    player_y += slideY;
    
    // Check collision while sliding
    int colRight = (int)(player_x + playerWidth - 1) / CELL_SIZE;
    int rowBottom = (int)(player_y + playerHeight) / CELL_SIZE;
    
    if (colRight < MAP_WIDTH && rowBottom < MAP_HEIGHT) {
        char rightTile = map[rowBottom][colRight];
        char bottomTile = map[rowBottom][colRight];
        
        // Stop sliding if hit solid wall or reached end of slope
        if (isSolidTile(rightTile) && rightTile != '/') {
            player_x -= slideX;
            player_y -= slideY;
        }
    }
    
    // Keep player grounded on slope
    onGround = true;
    velocityY = 0;
} else {
    // Reset rotation when not on slope
    playerRotation = 0.f;
}
        // Game over input
        if (gameOver) {
            static bool upPressed = false, downPressed = false, enterPressed = false;
            
            if (Keyboard::isKeyPressed(Keyboard::Up)) {
                if (!upPressed) {
                    gameOverSelection = (gameOverSelection - 1 + 2) % 2;
                    upPressed = true;
                }
            } else upPressed = false;
            
            if (Keyboard::isKeyPressed(Keyboard::Down)) {
                if (!downPressed) {
                    gameOverSelection = (gameOverSelection + 1) % 2;
                    downPressed = true;
                }
            } else downPressed = false;

            
            if (Keyboard::isKeyPressed(Keyboard::Return) || Keyboard::isKeyPressed(Keyboard::Space)) {
                if (!enterPressed) {
                    if (gameOverSelection == 0) {
                        // RESTART
                        lives = 3;
                        score = 0;
                        comboStreak = 0;
                        comboTimer = 0;
                        player_x = 80.f;
                        player_y = 128.f;
                        velocityY = 0;
                        vx = 0;
                        onGround = false;
                        facing = 1;
                        inventoryCount = 0;
                        invulnerable = false;
                        invulnTimer = 0;
                        spawnEnemies(enemies, enemyCount);
                        levelStartTime = gameClock.getElapsedTime().asSeconds();
                        gameOver = false;
                    } else {
                        window.close();
                    }
                    enterPressed = true;
                }
            } else enterPressed = false;
        }
        
        // Pause menu input
        if (isPaused && !gameOver) {
            static bool upWasPressed = false, downWasPressed = false, enterWasPressed = false;
            
            if (Keyboard::isKeyPressed(Keyboard::Up)) {
                if (!upWasPressed) {
                    selectedButton = (selectedButton - 1 + 2) % 2;
                    upWasPressed = true;
                }
            } else upWasPressed = false;
            
            if (Keyboard::isKeyPressed(Keyboard::Down)) {
                if (!downWasPressed) {
                    selectedButton = (selectedButton + 1) % 2;
                    downWasPressed = true;
                }
            } else downWasPressed = false;
            
            if (Keyboard::isKeyPressed(Keyboard::Return) || Keyboard::isKeyPressed(Keyboard::Space)) {
                if (!enterWasPressed) {
                    if (selectedButton == 0) {
                        isPaused = false;
                        clock.restart();
                    } else {
                        window.close();
                    }
                    enterWasPressed = true;
                }
            } else enterWasPressed = false;
        }

        // Check wave completion and spawn next wave
if (!isPaused && !gameOver) {
    if (checkLevelClear(enemies, enemyCount)) {
        currentWave++;
        
        if (currentWave < maxWaves) {
            // Spawn next wave
            if (currentWave == 1) {
                spawnWave2Skeletons(enemies, enemyCount);
            } else if (currentWave == 2) {
                spawnWave3Chelnov(enemies, enemyCount, map);
            } else if (currentWave == 3) {
                spawnWave4Invisible(enemies, enemyCount, map);
            }
            
            // Small delay/notification (optional)
            score += 200;  // Wave clear bonus
        } else {
            // All waves complete!
            score += 1000;
            // You can transition to next level here
        }
    }
}
// Check level clear
if (checkLevelClear(enemies, enemyCount)) {
    if (!levelCompleted[currentLevel]) {  // First time clearing
        score += 1000;
        levelCompleted[currentLevel] = true;
        
        // Unlock next level
        if (currentLevel < TOTAL_LEVELS && unlockedLevels == currentLevel) {
            unlockedLevels++;
        }
        
        // Optional: Show completion message
        // You can add a congratulations screen here
    }
}
        
        // UPDATE
        if (!isPaused && !gameOver) {
            // Update timers
            if (comboStreak > 0) {
                comboTimer -= dt;
                if (comboTimer <= 0) {
                    comboStreak = 0;
                    comboTimer = 0;
                }
            }
            
            if (invulnerable) {
                invulnTimer -= dt;
                if (invulnTimer <= 0) {
                    invulnerable = false;
                    invulnTimer = 0;
                }
            }
            
            // Player input
            handlePlayerInput(map, player_x, player_y, velocityY, onGround, facing, 
                            playerHeight, playerWidth, vx, speed);
            
            // Gravity
            playerGravity(map, player_y, velocityY, onGround, player_x, playerHeight, playerWidth);
            
            // Vacuum direction
            if (Keyboard::isKeyPressed(Keyboard::A)) vacuumDir = 0;
            else if (Keyboard::isKeyPressed(Keyboard::D)) vacuumDir = 1;
            else if (Keyboard::isKeyPressed(Keyboard::W)) vacuumDir = 2;
            else if (Keyboard::isKeyPressed(Keyboard::S)) vacuumDir = 3;
            else vacuumDir = (facing == 1 ? 1 : 0);
            
            suctionActive = Keyboard::isKeyPressed(Keyboard::Space);

            // Release captured enemies with E key
            static bool eKeyPressed = false;
            if (Keyboard::isKeyPressed(Keyboard::E))
            {
                if (!eKeyPressed && inventoryCount > 0)
                {
                    releaseEnemiesAsProjectiles(enemies, enemyCount, inventoryCount,
                                                player_x, player_y, facing, score);
                    eKeyPressed = true;
                }
            }
            else
            {
                eKeyPressed = false;
            }
suctionTimer += 0.25f;

// Handle suction
handleSuction(suctionActive, vacuumDir, player_x, player_y, playerWidth, playerHeight,
              enemies, enemyCount, inventoryCount, maxCapacity, score, comboStreak,
              comboTimer, onGround, suctionRange, suctionSpeed, map);

// Update enemies
for (int i = 0; i < enemyCount; i++)
{
    if (!enemies[i].isCaptured)
    {
        updateEnemy(enemies[i], map);

        // Collision with player
        if (!invulnerable)
        {
            // SKIP collision if this is a projectile (released enemy)
            if (enemies[i].suctionProgress < 0)
            {
                continue; // Don't hurt player with our own projectiles
            }

            FloatRect playerRect(player_x, player_y, playerWidth, playerHeight);
            FloatRect enemyRect(enemies[i].x, enemies[i].y, enemies[i].width, enemies[i].height);

            if (playerRect.intersects(enemyRect))
            {
                lives--;
                score -= 50;
                player_x = 80.f;
                player_y = 128.f;
                velocityY = 0;
                vx = 0;
                onGround = false;
                invulnerable = true;
                invulnTimer = 2.0f;
                inventoryCount = 0;

                if (lives <= 0)
                {
                    score -= 200;
                    gameOver = true;
                }
            }
        }
    }
            }

            // Check projectile hits on other enemies
            for (int i = 0; i < enemyCount; i++)
            {
                if (!enemies[i].isCaptured && enemies[i].suctionProgress < 0)
                { // Projectile
                    for (int j = 0; j < enemyCount; j++)
                    {
                        if (i != j && !enemies[j].isCaptured && enemies[j].suctionProgress >= 0)
                        {
                            FloatRect projRect(enemies[i].x, enemies[i].y, enemies[i].width, enemies[i].height);
                            FloatRect targetRect(enemies[j].x, enemies[j].y, enemies[j].width, enemies[j].height);

                            if (projRect.intersects(targetRect))
                            {
                                enemies[j].isCaptured = true; // Defeat target
                                enemies[i].isCaptured = true; // Remove projectile
                                score += 100;                 // Bonus points
                                break;
                            }
                        }
                    }
                }
            }
            // Check if player fell off
            if (player_y > 900) {
                lives--;
                score -= 50;
                player_x = 80.f;
                player_y = 128.f;
                velocityY = 0;
                vx = 0;
                onGround = false;
                invulnerable = true;
                invulnTimer = 2.0f;
                inventoryCount = 0;
                
                if (lives <= 0) {
                    score -= 200;
                    gameOver = true;
                }
            }
            
            // Check level clear
            if (checkLevelClear(enemies, enemyCount)) {
                score += 1000;
            }
        }
        
        // RENDER
        window.clear();
        displayLevel(window, map, bgSprite, blockSprite, platformTex, wallLeftTex, 
                    wallRightTex, centerTex, slopeTex);
        
        // Draw enemies
        for (int i = 0; i < enemyCount; i++) {
            drawEnemy(window, enemies[i]);
        }
        
        // Draw player
        float scaleX = (facing == 1) ? 3.f : -3.f;
        playerSprite.setScale(scaleX, 3.f);
        if (facing == -1) {
            playerSprite.setPosition(player_x + playerWidth, player_y);
        } else {
            playerSprite.setPosition(player_x, player_y);
        }
        
        if (invulnerable) {
            if (fmod(invulnTimer, 0.3f) < 0.15f) window.draw(playerSprite);
        } else {
            window.draw(playerSprite);
        }
        
        // Draw vacuum beam
        drawRainbowBeam(window, suctionActive, vacuumDir, player_x, player_y, 
                       playerWidth, playerHeight, suctionRange, suctionTimer);
        
        // Draw inventory
        for (int i = 0; i < inventoryCount; i++) {
            RectangleShape slot(Vector2f(20, 20));
            slot.setPosition(10.f + i * 26.f, 10.f);
            slot.setFillColor(Color::Yellow);
            slot.setOutlineColor(Color::Black);
            slot.setOutlineThickness(2);
            window.draw(slot);
        }
        
        // Draw UI
        drawUI(window, font, lives, score, gameClock, levelStartTime);
        
        if (isPaused) {
            drawPauseMenu(window, font, selectedButton);
        }
        
        if (gameOver) {
            drawGameOverMenu(window, font, gameOverSelection);
        }
        
        window.display();
    }
    
    // Cleanup
    for (int i = 0; i < MAP_HEIGHT; i++) {
        delete[] map[i];
    }
    delete[] map;
    
    return 0;
}
void loadLevel1(char** map) {
    for (int i = 1; i < 13; i++) {
        map[i][0] = 'L';
        map[i][17] = 'R';
    }
    for (int j = 3; j <= 14; j++) map[2][j] = '#';
    for (int j = 1; j <= 5; j++) map[4][j] = '#';
    for (int j = 12; j <= 16; j++) map[4][j] = '#';
    for (int j = 3; j <= 7; j++) map[6][j] = '#';
    for (int j = 10; j <= 14; j++) map[6][j] = '#';

    map[7][8] = 'C'; map[7][9] = 'C';
    for (int i = 3; i <= 6; i++) { map[i][8] = 'C'; map[i][9] = 'C'; }
    for (int i = 8; i <= 10; i++) { map[i][8] = 'C'; map[i][9] = 'C'; }

    for (int j = 1; j <= 5; j++) map[8][j] = '#';
    for (int j = 12; j <= 16; j++) map[8][j] = '#';
    for (int j = 3; j <= 14; j++) map[10][j] = '#';

    for (int j = 0; j < MAP_WIDTH; j++) {
        map[0][j] = 'T';
        map[12][j] = 'B';
    }
}

void loadLevel2(char** map) {
    // Clear map
    for (int i = 0; i < MAP_HEIGHT; i++)
        for (int j = 0; j < MAP_WIDTH; j++)
            map[i][j] = '.';

    // Walls & borders
    for (int i = 1; i < 13; i++) {
        map[i][0] = 'L';
        map[i][17] = 'R';
    }
    for (int j = 0; j < MAP_WIDTH; j++) {
        map[0][j] = 'T';
        map[11][j] = 'B';
    }

    // Row 2: 2 straight blocks
    map[2][1] = '#';
    map[2][2] = '#';

    // Row 6: 2 straight blocks
    map[6][1] = '#';
    map[6][2] = '#';

    // Row 8: 3 straight blocks
    map[8][1] = '#';
    map[8][2] = '#';
    map[8][3] = '#';

    map[8][8] ='#';
    map[8][9] = '#';
    map[8][10] = '#';

    // Row 10: 4 straight blocks
    map[10][1] = '#';
    map[10][2] = '#';
    map[10][3] = '#';
    map[10][4] = '#';

    int slopeX = 2;
// Move slope DOWN
//int startRow = 9;   // was 2
//int startCol = 2;   // stays the same

//map[startRow][startCol] = '/';
int slopeStartRow = 2;
int slopeStartCol = 3;
int slopeLength = 6;  // 6 tiles diagonal

for (int i = 0; i < slopeLength; i++) {
    int row = slopeStartRow + i;
    int col = slopeStartCol + i;
    if (row < MAP_HEIGHT && col < MAP_WIDTH) {
        map[row][col] = '/';
    }
}
    // Ending straight platform after slope
    map[8][slopeX] = '#';
    map[8][slopeX + 1] = '#';

        // RANDOMIZED FLOATING PLATFORMS (non-touching)
    srand(time(0));

    const int PLATFORM_COUNT = 4;
    bool usedRow[MAP_HEIGHT] = { false };

    // To track used columns for no-touching rule
    bool occupiedCol[MAP_WIDTH] = { false };

    for (int p = 0; p < PLATFORM_COUNT; p++) {

        // Pick a unique row between 2 and 11
        int row;
        do {
            row = rand() % 10 + 2;
        } while (usedRow[row]);

        usedRow[row] = true;

        // Random length 2–5
        int len = (rand() % 4) + 2;

        // Try to place without touching previous platforms
        int colStart;
        bool validPlacement = false;

        for (int attempt = 0; attempt < 20 && !validPlacement; attempt++) {

            colStart = 9 + rand() % (MAP_WIDTH - 11);  
            int colEnd = colStart + len - 1;

            // Check boundaries
            if (colEnd >= MAP_WIDTH - 1)
                continue;

            // Check no touching: need one full column empty around it
            bool bad = false;

            for (int c = colStart - 1; c <= colEnd + 1; c++) {
                if (c >= 0 && c < MAP_WIDTH && occupiedCol[c]) {
                    bad = true;
                    break;
                }
            }

            if (!bad)
                validPlacement = true;
        }

        // Mark columns occupied (with spacing)
        for (int c = colStart - 1; c <= colStart + len; c++) {
            if (c >= 0 && c < MAP_WIDTH)
                occupiedCol[c] = true;
        }

        // Place tiles
        for (int c = 0; c < len; c++) {
            map[row][colStart + c] = '#';
        }
    }


}


void displayLevel(RenderWindow& window, char** map, Sprite& bgSprite, Sprite& blockSprite,
                  Texture& platformTex, Texture& wallLeftTex, Texture& wallRightTex,
                  Texture& centerTex, Texture& slopeTex) {
    window.draw(bgSprite);
    sf::Sprite slopeSprite;
slopeSprite.setTexture(slopeTex);
slopeSprite.setOrigin(0, slopeTex.getSize().y); // anchor at bottom-left

    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            char tile = map[i][j];
            
            if (tile == '#') {
                blockSprite.setTexture(platformTex);
                blockSprite.setPosition(j * CELL_SIZE, i * CELL_SIZE);
                window.draw(blockSprite);
            }
            else if (tile == 'L') {
                blockSprite.setTexture(wallLeftTex);
                blockSprite.setPosition(j * CELL_SIZE, i * CELL_SIZE);
                window.draw(blockSprite);
            }
            else if (tile == 'R') {
                blockSprite.setTexture(wallRightTex);
                blockSprite.setPosition(j * CELL_SIZE, i * CELL_SIZE);
                window.draw(blockSprite);
            }
            else if (tile == 'T' || tile == 'B') {
                blockSprite.setTexture(platformTex);
                blockSprite.setPosition(j * CELL_SIZE, i * CELL_SIZE);
                window.draw(blockSprite);
            }
            else if (tile == 'C') {
                blockSprite.setTexture(centerTex);
                blockSprite.setPosition(j * CELL_SIZE, i * CELL_SIZE);
                window.draw(blockSprite);
            }
            else if (tile == '/')
            {
                slopeSprite.setOrigin(0, slopeTex.getSize().y);
                slopeSprite.setRotation(0);
                slopeSprite.setScale(1, 1);
                slopeSprite.setPosition(2 * CELL_SIZE, 9 * CELL_SIZE);
                window.draw(slopeSprite);
            }
            else if (tile == '\\')
            {
                blockSprite.setTexture(slopeTex);
                blockSprite.setPosition(j * CELL_SIZE, i * CELL_SIZE + CELL_SIZE);
                window.draw(blockSprite);
                blockSprite.setRotation(0);
            }
        }
        
    }
}
void playerGravity(char** map, float& player_y, float& velocityY, bool& onGround,
                   float player_x, int playerHeight, int playerWidth) {
    const float gravity = 1.0f;
    const float terminalVelocity = 20.f;
    
    if (!onGround) {
        velocityY += gravity;
        if (velocityY > terminalVelocity) velocityY = terminalVelocity;
    }
    
    // NEW: Check if on slope - if so, prevent normal gravity
    int colLeft = (int)(player_x) / CELL_SIZE;
    int colRight = (int)(player_x + playerWidth - 1) / CELL_SIZE;
    int colCenter = (int)(player_x + playerWidth / 2) / CELL_SIZE;
    int rowBottom = (int)(player_y + playerHeight) / CELL_SIZE;
    
    bool onSlopeNow = false;
    if (rowBottom >= 0 && rowBottom < MAP_HEIGHT) {
        if (map[rowBottom][colLeft] == '/' || 
            map[rowBottom][colCenter] == '/' || 
            map[rowBottom][colRight] == '/') {
            onSlopeNow = true;
        }
    }
    
    // If on slope, don't apply gravity - sliding handles movement
    if (onSlopeNow) {
        onGround = true;
        velocityY = 0;
        return;
    }

    
    float nextY = player_y + velocityY;
    
    int rowBottomNew = (int)(nextY + playerHeight - 1) / CELL_SIZE;
    int rowTop = (int)(nextY) / CELL_SIZE;
    
    if (velocityY < 0) {
        char topLeft = (rowTop >= 0 && colLeft < MAP_WIDTH) ? map[rowTop][colLeft] : '#';
        char topRight = (rowTop >= 0 && colRight < MAP_WIDTH) ? map[rowTop][colRight] : '#';
        
        // FIX: Use isSolidTile() instead of checking for '.'
        if (isSolidTile(topLeft) || isSolidTile(topRight)) {
            velocityY = 0;
            player_y = (rowTop + 1) * CELL_SIZE;
        } else {
            player_y = nextY;
        }
    } else {
    // Calculate which row the player's bottom will be in
    int testRow = (int)((player_y + playerHeight + velocityY) / CELL_SIZE);

    char bottomLeft = map[testRow][colLeft];
    char bottomRight = map[testRow][colRight];

    if (isSolidTile(bottomLeft) || isSolidTile(bottomRight))
    {
        // Snap player to stand exactly on top of the solid block
        player_y = (float)(testRow * CELL_SIZE - playerHeight);
        velocityY = 0;
        onGround = true;
    }
    else
    {
        onGround = false;
        player_y += velocityY;
    }
}
}

void handlePlayerInput(char** map, float& player_x, float& player_y, float& velocityY,
                       bool& onGround, int& facing, int playerHeight, int playerWidth,
                       float& vx, float speed)
{
    // ------------------------
    // OLD-STYLE HORIZONTAL MOVEMENT
    // ------------------------
    float moveX = 0.f;

    if (Keyboard::isKeyPressed(Keyboard::Left)) {
        moveX -= speed;
        facing = -1;
    }
    if (Keyboard::isKeyPressed(Keyboard::Right)) {
        moveX += speed;
        facing = 1;
    }

    float nextX = player_x + moveX;

    // Calculate tile rows/columns
    int rowTop    = (int)(player_y) / CELL_SIZE;
    int rowMid    = (int)(player_y + playerHeight / 2) / CELL_SIZE;
    int rowBottom = (int)(player_y + playerHeight - 1) / CELL_SIZE;

    int colLeft  = (int)(nextX) / CELL_SIZE;
    int colRight = (int)(nextX + playerWidth - 1) / CELL_SIZE;

    // Helper to check solid tiles
    auto isSolid = [&](char t) {
        return (t != '.' && t != '/');   // ONLY . and / are walkable
    };

    // Read tiles safely
    char tl = map[rowTop][colLeft];
    char ml = map[rowMid][colLeft];
    char bl = map[rowBottom][colLeft];

    char tr = map[rowTop][colRight];
    char mr = map[rowMid][colRight];
    char br = map[rowBottom][colRight];

    bool leftBlocked =
        isSolid(tl) || isSolid(ml) || isSolid(bl);

    bool rightBlocked =
        isSolid(tr) || isSolid(mr) || isSolid(br);

    // Move only if not blocked
    if (moveX < 0 && !leftBlocked)
        player_x = nextX;
    else if (moveX > 0 && !rightBlocked)
        player_x = nextX;

    // Horizontal velocity (unused—keep zero so no sliding)
    vx = 0;

    // ------------------------
    // Jump
    // ------------------------
    if (Keyboard::isKeyPressed(Keyboard::Up) && onGround) {
        velocityY = -18.f;
        onGround = false;
    }
}


bool isSolidTile(char tile) {
    return (tile == '#' || tile == 'L' || tile == 'R' || tile == 'T' || tile == 'B' || tile == 'C' || tile == '\\' || tile =='/');
}

bool isOnSlope(char** map, float player_x, float player_y, int playerHeight, int playerWidth) {
    int colLeft = (int)(player_x) / CELL_SIZE;
    int colRight = (int)(player_x + playerWidth - 1) / CELL_SIZE;
    int colCenter = (int)(player_x + playerWidth / 2) / CELL_SIZE;
    
    // Check one tile below the player's feet
    int rowBottom = (int)(player_y + playerHeight) / CELL_SIZE;
    int rowBelow = rowBottom + 1;
    
    // Check if any tile the player is touching is a slope
    if (rowBottom >= 0 && rowBottom < MAP_HEIGHT) {
        char bottomLeft = map[rowBottom][colLeft];
        char bottomCenter = map[rowBottom][colCenter];
        char bottomRight = map[rowBottom][colRight];
        
        if (bottomLeft == '/' || bottomCenter == '/' || bottomRight == '/') {
            return true;
        }
    }
    
    // Also check the tile directly below
    if (rowBelow >= 0 && rowBelow < MAP_HEIGHT) {
        char belowLeft = map[rowBelow][colLeft];
        char belowCenter = map[rowBelow][colCenter];
        char belowRight = map[rowBelow][colRight];
        
        if (belowLeft == '/' || belowCenter == '/' || belowRight == '/') {
            return true;
        }
    }
    
    return false;
}
void spawnEnemies(Enemy* enemies, int& enemyCount) {
    enemyCount = 0;
    float TILE = 64.f;
    
    // 8 GHOSTS
    enemies[enemyCount].x = 3 * TILE;
    enemies[enemyCount].y = 2 * TILE - 40;
    enemies[enemyCount].type = GHOST;
    enemies[enemyCount].width = 48.f;
    enemies[enemyCount].height = 48.f;
    enemies[enemyCount].speed = 0.3f;
    enemies[enemyCount].dir = 1;
    enemies[enemyCount].isCaptured = false;
    enemies[enemyCount].suctionProgress = 0;
    enemies[enemyCount].tex.loadFromFile("Data/ghost.png");
    enemies[enemyCount].spr.setTexture(enemies[enemyCount].tex);
    enemies[enemyCount].spr.setScale(1.5f, 1.5f);
    enemyCount++;
    
    enemies[enemyCount] = enemies[enemyCount - 1];
    enemies[enemyCount].x = 12 * TILE;
    enemies[enemyCount].dir = -1;
    enemyCount++;
    
    enemies[enemyCount] = enemies[0];
    enemies[enemyCount].x = 2 * TILE;
    enemies[enemyCount].y = 4 * TILE - 40;
    enemyCount++;
    
    enemies[enemyCount] = enemies[0];
    enemies[enemyCount].x = 14 * TILE;
    enemies[enemyCount].y = 4 * TILE - 40;
    enemies[enemyCount].dir = -1;
    enemyCount++;
    
    enemies[enemyCount] = enemies[0];
    enemies[enemyCount].x = 4 * TILE;
    enemies[enemyCount].y = 6 * TILE - 40;
    enemyCount++;
    
    enemies[enemyCount] = enemies[0];
    enemies[enemyCount].x = 12 * TILE;
    enemies[enemyCount].y = 6 * TILE - 40;
    enemies[enemyCount].dir = -1;
    enemyCount++;
    
    enemies[enemyCount] = enemies[0];
    enemies[enemyCount].x = 2 * TILE;
    enemies[enemyCount].y = 8 * TILE - 40;
    enemyCount++;
    
    enemies[enemyCount] = enemies[0];
    enemies[enemyCount].x = 14 * TILE;
    enemies[enemyCount].y = 8 * TILE - 40;
    enemies[enemyCount].dir = -1;
    enemyCount++;
    
    // 4 SKELETONS
    float SKELETON_OFFSET = 64.f - 4.f;
    
    enemies[enemyCount].x = 3 * TILE;
    enemies[enemyCount].y = 4 * TILE - SKELETON_OFFSET;
    enemies[enemyCount].type = SKELETON;
    enemies[enemyCount].width = 48.f;
    enemies[enemyCount].height = 64.f;
    enemies[enemyCount].speed = 0.5f;
    enemies[enemyCount].dir = 1;
    enemies[enemyCount].vy = 0;
    enemies[enemyCount].onGround = false;
    enemies[enemyCount].isCaptured = false;
    enemies[enemyCount].suctionProgress = 0;
    enemies[enemyCount].tex.loadFromFile("Data/skeleton.png");
    enemies[enemyCount].spr.setTexture(enemies[enemyCount].tex);
    enemies[enemyCount].spr.setScale(1.5f, 1.5f);
    enemyCount++;
    
    enemies[enemyCount] = enemies[enemyCount - 1];
    enemies[enemyCount].x = 13 * TILE;
    enemies[enemyCount].dir = -1;
    enemyCount++;
    
    enemies[enemyCount] = enemies[enemyCount - 2];
    enemies[enemyCount].x = 4 * TILE;
    enemies[enemyCount].y = 10 * TILE - SKELETON_OFFSET;
    enemyCount++;
    
    enemies[enemyCount] = enemies[enemyCount - 1];
    enemies[enemyCount].x = 12 * TILE;
    enemies[enemyCount].dir = -1;
    enemyCount++;
}
void updateEnemy(Enemy& enemy, char** map) {
    // Handle projectile mode (released enemies)
    if (enemy.suctionProgress < 0) {
        enemy.x += enemy.dir * enemy.speed;
        
        // Check if hit wall
        int col = (int)((enemy.x + enemy.width/2) / CELL_SIZE);
        int row = (int)((enemy.y + enemy.height/2) / CELL_SIZE);
        
        if (col < 0 || col >= MAP_WIDTH || isSolidTile(map[row][col])) {
            enemy.isCaptured = true;  // Remove projectile
        }
        return;  // Skip normal AI
    }
    
    // Normal enemy behavior (rest of original code)
    if (enemy.type == GHOST) {
        float nextX = enemy.x + enemy.dir * enemy.speed;
        
        int row = (int)((enemy.y + enemy.height / 2) / CELL_SIZE);
        int leftCol = (int)(nextX) / CELL_SIZE;
        int rightCol = (int)(nextX + enemy.width - 1) / CELL_SIZE;
        
        char leftTile = (row < MAP_HEIGHT && leftCol < MAP_WIDTH) ? map[row][leftCol] : '#';
        char rightTile = (row < MAP_HEIGHT && rightCol < MAP_WIDTH) ? map[row][rightCol] : '#';
        
        if (isSolidTile(leftTile) || isSolidTile(rightTile)) {
            enemy.dir *= -1;
        } else {
            enemy.x = nextX;
        }
        
        if (rand() % 200 == 0) enemy.dir *= -1;
    }
    else if (enemy.type == SKELETON) {
        // ... rest of skeleton code stays the same
        float nextX = enemy.x + enemy.dir * enemy.speed;
        
        int rowMid = (int)((enemy.y + enemy.height / 2) / CELL_SIZE);
        int leftCol = (int)(nextX) / CELL_SIZE;
        int rightCol = (int)(nextX + enemy.width - 1) / CELL_SIZE;
        
        char leftTile = (rowMid < MAP_HEIGHT && leftCol < MAP_WIDTH) ? map[rowMid][leftCol] : '#';
        char rightTile = (rowMid < MAP_HEIGHT && rightCol < MAP_WIDTH) ? map[rowMid][rightCol] : '#';
        bool hitWall = isSolidTile(leftTile) || isSolidTile(rightTile);
        
        bool leftEdge = false, rightEdge = false;
        
        if (enemy.dir < 0) {
            int edgeCheckCol = (int)(nextX) / CELL_SIZE;
            int groundCheckRow = (int)((enemy.y + enemy.height + 1) / CELL_SIZE);
            char groundTile = (groundCheckRow < MAP_HEIGHT && edgeCheckCol < MAP_WIDTH) ? map[groundCheckRow][edgeCheckCol] : '#';
            leftEdge = !isSolidTile(groundTile);
        } else {
            int edgeCheckCol = (int)(nextX + enemy.width - 1) / CELL_SIZE;
            int groundCheckRow = (int)((enemy.y + enemy.height + 1) / CELL_SIZE);
            char groundTile = (groundCheckRow < MAP_HEIGHT && edgeCheckCol < MAP_WIDTH) ? map[groundCheckRow][edgeCheckCol] : '#';
            rightEdge = !isSolidTile(groundTile);
        }
        
        if (hitWall || leftEdge || rightEdge) {
            enemy.dir *= -1;
        } else {
            enemy.x = nextX;
        }
        
        enemy.vy += 1.0f;
        if (enemy.vy > 15.0f) enemy.vy = 15.0f;
        
        float nextY = enemy.y + enemy.vy;
        
        int colLeft = (int)(enemy.x) / CELL_SIZE;
        int colRight = (int)(enemy.x + enemy.width - 1) / CELL_SIZE;
        int rowBottomNew = (int)(nextY + enemy.height - 1) / CELL_SIZE;
        int rowTop = (int)(nextY) / CELL_SIZE;
        
        if (enemy.vy < 0) {
            char topLeft = (rowTop < MAP_HEIGHT && colLeft < MAP_WIDTH) ? map[rowTop][colLeft] : '#';
            char topRight = (rowTop < MAP_HEIGHT && colRight < MAP_WIDTH) ? map[rowTop][colRight] : '#';
            
            if (isSolidTile(topLeft) || isSolidTile(topRight)) {
                enemy.vy = 0;
                enemy.y = (rowTop + 1) * CELL_SIZE;
            } else {
                enemy.y = nextY;
            }
        } else {
            char bottomLeft = (rowBottomNew < MAP_HEIGHT && colLeft < MAP_WIDTH) ? map[rowBottomNew][colLeft] : '#';
            char bottomRight = (rowBottomNew < MAP_HEIGHT && colRight < MAP_WIDTH) ? map[rowBottomNew][colRight] : '#';
            
            if (isSolidTile(bottomLeft) || isSolidTile(bottomRight)) {
                enemy.vy = 0;
                enemy.onGround = true;
                enemy.y = rowBottomNew * CELL_SIZE - enemy.height;
            } else {
                enemy.onGround = false;
                enemy.y = nextY;
            }
        }
        
        if (rand() % 150 == 0) enemy.dir *= -1;
    }
}

bool hasLineOfSight(float x1, float y1, float x2, float y2, char** map) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    float distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return true;
    
    dx /= distance;
    dy /= distance;
    
    int steps = (int)(distance / 8);
    for (int i = 1; i < steps; i++) {
        float checkX = x1 + dx * i * 8;
        float checkY = y1 + dy * i * 8;
        
        int col = (int)(checkX / CELL_SIZE);
        int row = (int)(checkY / CELL_SIZE);
        
        if (row >= 0 && row < MAP_HEIGHT && col >= 0 && col < MAP_WIDTH) {
            char tile = map[row][col];
            // Only block on solid walls, not slopes
            if (tile == '#' || tile == 'L' || tile == 'R' || tile == 'T' || tile == 'B' || tile == 'C') {
                return false;
            }
            // Slopes '/' and '\\' don't block line of sight
        }
    }
    
    return true;
}
void drawEnemy(RenderWindow& window, Enemy& enemy) {
    if (enemy.isCaptured) return;
    
    if (enemy.dir < 0) {
        enemy.spr.setScale(-1.5f, 1.5f);
        enemy.spr.setPosition(enemy.x + enemy.width, enemy.y);
    } else {
        enemy.spr.setScale(1.5f, 1.5f);
        enemy.spr.setPosition(enemy.x, enemy.y);
    }
    
    window.draw(enemy.spr);
}

FloatRect getSuctionHitbox(int vacuumDir, float player_x, float player_y,
                           int playerWidth, int playerHeight, float suctionRange) {
    float beamHeight = 80.f;
    float startY = player_y + playerHeight * 0.2f;
    
    if (vacuumDir == 1)
        return FloatRect(player_x + playerWidth, startY, suctionRange, beamHeight);
    if (vacuumDir == 0)
        return FloatRect(player_x - suctionRange, startY, suctionRange, beamHeight);
    if (vacuumDir == 2)
        return FloatRect(player_x, player_y - suctionRange, beamHeight, suctionRange);
    if (vacuumDir == 3)
        return FloatRect(player_x, player_y + playerHeight, beamHeight, suctionRange);
    
    return FloatRect(0, 0, 0, 0);
}

void handleSuction(bool suctionActive, int vacuumDir, float player_x, float player_y,
                   int playerWidth, int playerHeight, Enemy* enemies, int enemyCount,
                   int& inventoryCount, int maxCapacity, int& score, int& comboStreak,
                   float& comboTimer, bool onGround, float suctionRange, float suctionSpeed, char** map) {
    if (!suctionActive) return;
    if (inventoryCount >= maxCapacity) return;
    
    FloatRect box = getSuctionHitbox(vacuumDir, player_x, player_y, playerWidth, playerHeight, suctionRange);
    
    float playerCenterX = player_x + playerWidth / 2;
    float playerCenterY = player_y + playerHeight / 2;
    
    for (int i = 0; i < enemyCount; i++) {
        Enemy& e = enemies[i];
        if (e.isCaptured) continue;
        
        FloatRect enemyRect(e.x, e.y, e.width, e.height);
        
        float enemyCenterX = e.x + e.width / 2;
        float enemyCenterY = e.y + e.height / 2;
        
        float dx = enemyCenterX - playerCenterX;
        float dy = enemyCenterY - playerCenterY;
        float dist = sqrt(dx * dx + dy * dy);
        
        bool inHitbox = box.intersects(enemyRect);
        bool closeRange = (dist < 80);  // Increased from 50 to 80

        // Line of sight check - but more lenient
        bool canSee = true;
        if (dist > 100) {  // Only check LOS for distant enemies
            canSee = hasLineOfSight(playerCenterX, playerCenterY, enemyCenterX, enemyCenterY, map);
        }
        
        // Suction works if enemy is in hitbox OR close range, AND can see (or is very close)
        if ((inHitbox || closeRange) && canSee) {
            // Pull towards player center
            float mouthX = playerCenterX;
            float mouthY = playerCenterY;
            
            float pullSpeed = suctionSpeed;
            if (dist < 80) pullSpeed *= 2.0f;  // Boost for close enemies
            if (dist < 40) pullSpeed *= 1.5f;  // Extra boost for very close
            
            float ex = e.x + e.width / 2;
            float ey = e.y + e.height / 2;
            
            float tx = mouthX - ex;
            float ty = mouthY - ey;
            float tdist = sqrt(tx * tx + ty * ty);
            
            if (tdist > 0.1f) {  // Prevent division by zero
                tx /= tdist;
                ty /= tdist;
            }
            
            e.x += tx * pullSpeed;
            e.y += ty * pullSpeed;
            
            e.suctionProgress += 2.0f;  // Increased from 1.0f to 2.0f for faster capture
            
            // Capture when enemy is close OR progress is high
            float captureDistance = 40.f;  // Reduced from suctionRange/2
            if (tdist < captureDistance || e.suctionProgress >= 40.0f) {  // Reduced from 60.0f
                e.isCaptured = true;
                inventoryCount++;
                
                int basePoints = (e.type == GHOST) ? 50 : 75;
                if (!onGround) basePoints += 150;
                
                float multiplier = 1.0f;
                if (comboStreak >= 5) multiplier = 2.0f;
                else if (comboStreak >= 3) multiplier = 1.5f;
                
                score += (int)(basePoints * multiplier);
                comboStreak++;
                comboTimer = 3.0f;
            }
        } else {
            // Decay suction progress slower
            if (e.suctionProgress > 0)
                e.suctionProgress -= 0.3f;  // Reduced from 0.5f
            if (e.suctionProgress < 0) e.suctionProgress = 0;
        }
    }
}
void drawRainbowBeam(RenderWindow& window, bool suctionActive, int vacuumDir,
                     float player_x, float player_y, int playerWidth, int playerHeight,
                     float suctionRange, float& suctionTimer) {
    if (!suctionActive) return;
    
    int segments = 20;
    float startWidth = 6;
    float endWidth = 50;
    
    Vector2f dir, start;
    
    // Calculate center of player sprite
    float centerX = player_x + playerWidth / 2.0f;
    float centerY = player_y + playerHeight / 2.0f;
    
    // Start beam from center based on direction
    if (vacuumDir == 1) {  // Right
        dir = Vector2f(1, 0);
        start = Vector2f(player_x + playerWidth, centerY);
    } else if (vacuumDir == 0) {  // Left
        dir = Vector2f(-1, 0);
        start = Vector2f(player_x, centerY);
    } else if (vacuumDir == 2) {  // Up
        dir = Vector2f(0, -1);
        start = Vector2f(centerX, player_y);
    } else {  // Down
        dir = Vector2f(0, 1);
        start = Vector2f(centerX, player_y + playerHeight);
    }
    
    Color colors[6] = {
        Color::Red,
        Color(255, 165, 0),
        Color::Yellow,
        Color::Green,
        Color(0, 127, 255),
        Color(139, 0, 255)
    };
    
    for (int i = 0; i < segments; i++) {
        float t0 = (float)i / segments;
        float t1 = (float)(i + 1) / segments;
        
        float width0 = startWidth + (endWidth - startWidth) * t0;
        float width1 = startWidth + (endWidth - startWidth) * t1;
        
        Vector2f p0 = start + Vector2f(dir.x * suctionRange * t0, dir.y * suctionRange * t0);
        Vector2f p1 = start + Vector2f(dir.x * suctionRange * t1, dir.y * suctionRange * t1);
        
        Vector2f perp(-dir.y, dir.x);
        
        Vertex quad[4];
        quad[0].position = Vector2f(p0.x + perp.x * (width0 / 2), p0.y + perp.y * (width0 / 2));
        quad[1].position = Vector2f(p0.x - perp.x * (width0 / 2), p0.y - perp.y * (width0 / 2));
        quad[2].position = Vector2f(p1.x - perp.x * (width1 / 2), p1.y - perp.y * (width1 / 2));
        quad[3].position = Vector2f(p1.x + perp.x * (width1 / 2), p1.y + perp.y * (width1 / 2));
        
        Color c = colors[i % 6];
        quad[0].color = c;
        quad[1].color = c;
        quad[2].color = c;
        quad[3].color = c;
        
        window.draw(quad, 4, Quads);
    }
}

void drawUI(RenderWindow& window, Font& font, int lives, int score, Clock& clock, float levelStartTime) {
    Text livesText;
    livesText.setFont(font);
    livesText.setCharacterSize(26);
    livesText.setFillColor(Color::Red);
    
    ostringstream ls;
    for (int i = 0; i < lives; i++) {
        ls << " - ";
    }
    livesText.setString(ls.str());
    livesText.setPosition(15, 10);
    window.draw(livesText);
    
    ostringstream ss;
    ss << setw(6) << setfill('0') << score;
    
    Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(26);
    scoreText.setFillColor(Color::White);
    scoreText.setString("SCORE " + ss.str());
    scoreText.setPosition(SCREEN_X - scoreText.getLocalBounds().width - 20, 10);
    window.draw(scoreText);
    
    float elapsedTime = clock.getElapsedTime().asSeconds() - levelStartTime;
    Text timeText;
    timeText.setFont(font);
    timeText.setCharacterSize(20);
    timeText.setFillColor(Color::Cyan);
    
    ostringstream ts;
    ts << (int)elapsedTime << "s";
    timeText.setString(ts.str());
    timeText.setPosition(scoreText.getPosition().x - timeText.getLocalBounds().width - 25, 13);
    window.draw(timeText);

    // Display current wave in Level 2
if (currentLevel == 2) {
    Text waveText;
    waveText.setFont(font);
    waveText.setCharacterSize(24);
    waveText.setFillColor(Color::Yellow);
    waveText.setString("WAVE " + to_string(currentWave + 1) + "/" + to_string(maxWaves));
    waveText.setPosition(SCREEN_X / 2 - 60, 10);
    window.draw(waveText);
}
}

bool checkLevelClear(Enemy* enemies, int enemyCount) {
    for (int i = 0; i < enemyCount; i++) {
        if (!enemies[i].isCaptured) return false;
    }
    return true;
}

void drawPauseMenu(RenderWindow& window, Font& font, int selectedButton) {
    RectangleShape overlay(Vector2f(SCREEN_X, SCREEN_Y));
    overlay.setFillColor(Color(0, 0, 0, 200));
    window.draw(overlay);
    
    float menuWidth = 500.f;
    float menuHeight = 350.f;
    float menuX = (SCREEN_X - menuWidth) / 2;
    float menuY = (SCREEN_Y - menuHeight) / 2;
    
    RectangleShape menuBg(Vector2f(menuWidth, menuHeight));
    menuBg.setPosition(menuX, menuY);
    menuBg.setFillColor(Color(30, 30, 50));
    menuBg.setOutlineColor(Color(100, 100, 255));
    menuBg.setOutlineThickness(4);
    window.draw(menuBg);
    
    Text titleText;
    titleText.setFont(font);
    titleText.setCharacterSize(48);
    titleText.setFillColor(Color::White);
    titleText.setString("PAUSED");
    titleText.setPosition(menuX + (menuWidth - titleText.getLocalBounds().width) / 2, menuY + 40);
    window.draw(titleText);
    
    float btnWidth = 350.f;
    float btnHeight = 65.f;
    float btnX = menuX + (menuWidth - btnWidth) / 2;
    float btn1Y = menuY + 160;
    float btn2Y = menuY + 245;
    
    RectangleShape resumeBtn(Vector2f(btnWidth, btnHeight));
    resumeBtn.setPosition(btnX, btn1Y);
    resumeBtn.setFillColor(selectedButton == 0 ? Color(80, 180, 80) : Color(60, 60, 80));
    resumeBtn.setOutlineColor(selectedButton == 0 ? Color::Yellow : Color(120, 120, 140));
    resumeBtn.setOutlineThickness(selectedButton == 0 ? 4 : 2);
    window.draw(resumeBtn);
    
    Text resumeText;
    resumeText.setFont(font);
    resumeText.setCharacterSize(32);
    resumeText.setFillColor(Color::White);
    resumeText.setString("RESUME");
    resumeText.setPosition(btnX + (btnWidth - resumeText.getLocalBounds().width) / 2, btn1Y + 15);
    window.draw(resumeText);
    
    RectangleShape quitBtn(Vector2f(btnWidth, btnHeight));
    quitBtn.setPosition(btnX, btn2Y);
    quitBtn.setFillColor(selectedButton == 1 ? Color(200, 80, 80) : Color(60, 60, 80));
    quitBtn.setOutlineColor(selectedButton == 1 ? Color::Yellow : Color(120, 120, 140));
    quitBtn.setOutlineThickness(selectedButton == 1 ? 4 : 2);
    window.draw(quitBtn);
    
    Text quitText;
    quitText.setFont(font);
    quitText.setCharacterSize(32);
    quitText.setFillColor(Color::White);
    quitText.setString("QUIT");
    quitText.setPosition(btnX + (btnWidth - quitText.getLocalBounds().width) / 2, btn2Y + 15);
    window.draw(quitText);
}

void drawGameOverMenu(RenderWindow& window, Font& font, int gameOverSelection) {
    RectangleShape overlay(Vector2f(SCREEN_X, SCREEN_Y));
    overlay.setFillColor(Color(0, 0, 0, 200));
    window.draw(overlay);
    
    Text over;
    over.setFont(font);
    over.setCharacterSize(90);
    over.setFillColor(Color::Red);
    over.setString("GAME OVER");
    over.setPosition(SCREEN_X / 2 - over.getLocalBounds().width / 2, 200);
    window.draw(over);
    
    Text retryBtn;
    retryBtn.setFont(font);
    retryBtn.setCharacterSize(50);
    retryBtn.setString("RETRY");
    retryBtn.setFillColor(gameOverSelection == 0 ? Color::Yellow : Color::White);
    retryBtn.setPosition(460, 380);
    window.draw(retryBtn);
    
    Text quitBtn;
    quitBtn.setFont(font);
    quitBtn.setCharacterSize(50);
    quitBtn.setString("QUIT");
    quitBtn.setFillColor(gameOverSelection == 1 ? Color::Yellow : Color::White);
    quitBtn.setPosition(480, 470);
    window.draw(quitBtn);
}

void showCongratulations(RenderWindow& window, Font& font, int level) {
    Text msg;
    msg.setFont(font);
    msg.setCharacterSize(48);
    msg.setFillColor(Color::White);
    msg.setString("CONGRATULATIONS!\nLevel " + to_string(level) + " Completed!");
    msg.setPosition(200, 250);

    Clock delay;
    while (delay.getElapsedTime().asSeconds() < 3.0f) {
        window.clear(Color::Black);
        window.draw(msg);
        window.display();
    }
}


// Spawn Wave 1: 4 Ghosts
void spawnWave1Ghosts(Enemy* enemies, int& enemyCount) {
    enemyCount = 0;
    float TILE = 64.f;
    
    // Positions ON platforms from Level 2
    // Remember Level 2 has platforms at rows 2, 6, 8, 10
    float positions[][2] = {
        {2*TILE, 2*TILE - 48},      // On row 2 platform
        {2*TILE, 6*TILE - 48},      // On row 6 platform
        {2*TILE, 8*TILE - 48},      // On row 8 platform
        {3*TILE, 10*TILE - 48}      // On row 10 platform
    };
    
    for (int i = 0; i < 4; i++) {
        enemies[enemyCount].type = GHOST;
        enemies[enemyCount].width = 48.f;
        enemies[enemyCount].height = 48.f;
        enemies[enemyCount].speed = 0.4f;
        enemies[enemyCount].isCaptured = false;
        enemies[enemyCount].suctionProgress = 0;
        
        enemies[enemyCount].tex.loadFromFile("Data/ghost.png");
        enemies[enemyCount].spr.setTexture(enemies[enemyCount].tex);
        enemies[enemyCount].spr.setScale(1.5f, 1.5f);
        
        enemies[enemyCount].x = positions[i][0];
        enemies[enemyCount].y = positions[i][1];
        enemies[enemyCount].dir = (i % 2 == 0) ? 1 : -1;
        
        enemyCount++;
    }
}
// Spawn Wave 2: 9 Skeletons
void spawnWave2Skeletons(Enemy* enemies, int& enemyCount) {
    enemyCount = 0;
    float TILE = 64.f;
    float sOffset = 64.f - 4.f;
    
    float positions[][2] = {
        {2*TILE, 4*TILE - sOffset},
        {5*TILE, 4*TILE - sOffset},
        {8*TILE, 4*TILE - sOffset},
        {11*TILE, 6*TILE - sOffset},
        {14*TILE, 6*TILE - sOffset},
        {3*TILE, 8*TILE - sOffset},
        {7*TILE, 8*TILE - sOffset},
        {10*TILE, 10*TILE - sOffset},
        {13*TILE, 10*TILE - sOffset}
    };
    
    for (int i = 0; i < 9; i++) {
        enemies[enemyCount].type = SKELETON;
        enemies[enemyCount].width = 48.f;
        enemies[enemyCount].height = 64.f;
        enemies[enemyCount].speed = 0.6f;
        enemies[enemyCount].vy = 0;
        enemies[enemyCount].onGround = false;
        enemies[enemyCount].isCaptured = false;
        enemies[enemyCount].suctionProgress = 0;
        
        // Load texture directly
        enemies[enemyCount].tex.loadFromFile("Data/skeleton.png");
        enemies[enemyCount].spr.setTexture(enemies[enemyCount].tex);
        enemies[enemyCount].spr.setScale(1.5f, 1.5f);
        
        enemies[enemyCount].x = positions[i][0];
        enemies[enemyCount].y = positions[i][1];
        enemies[enemyCount].dir = (i % 2 == 0) ? 1 : -1;
        
        enemyCount++;
    }
}

void spawnWave3Chelnov(Enemy* enemies, int& enemyCount, char** map) {
    enemyCount = 0;
    float TILE = 64.f;
    
    // Find all random floating platforms (right side of map)
    std::vector<Vector2f> platformPositions;
    
    for (int row = 2; row < 12; row++) {
        for (int col = 9; col < MAP_WIDTH - 1; col++) {
            // Check if this is a platform tile
            if (map[row][col] == '#') {
                // Check if there's empty space above (so enemy can spawn)
                if (row > 0 && map[row-1][col] == '.') {
                    platformPositions.push_back(Vector2f(col * TILE, row * TILE - 64));
                }
            }
        }
    }
    
    // Spawn 4 Chelnov on random platforms (if we found enough)
    int spawnCount = std::min(4, (int)platformPositions.size());
    
    // Shuffle to get random platforms
    for (int i = 0; i < spawnCount; i++) {
        int randIndex = rand() % platformPositions.size();
        
        enemies[enemyCount].type = SKELETON;
        enemies[enemyCount].width = 48.f;
        enemies[enemyCount].height = 64.f;
        enemies[enemyCount].speed = 0.8f;
        enemies[enemyCount].vy = 0;
        enemies[enemyCount].onGround = false;
        enemies[enemyCount].isCaptured = false;
        enemies[enemyCount].suctionProgress = 0;
        
        enemies[enemyCount].tex.loadFromFile("Data/skeleton.png");
        enemies[enemyCount].spr.setTexture(enemies[enemyCount].tex);
        enemies[enemyCount].spr.setScale(1.5f, 1.5f);
        
        enemies[enemyCount].x = platformPositions[randIndex].x;
        enemies[enemyCount].y = platformPositions[randIndex].y;
        enemies[enemyCount].dir = (i % 2 == 0) ? 1 : -1;
        
        // Remove used platform so we don't spawn twice on same spot
        platformPositions.erase(platformPositions.begin() + randIndex);
        
        enemyCount++;
    }
}
// Spawn Wave 4: 3 Invisible Man
void spawnWave4Invisible(Enemy* enemies, int& enemyCount, char** map) {
    enemyCount = 0;
    float TILE = 64.f;
    
    // Find platforms on the right side (including slope end and random platforms)
    std::vector<Vector2f> platformPositions;
    
    for (int row = 2; row < 12; row++) {
        for (int col = 8; col < MAP_WIDTH - 1; col++) {
            if (map[row][col] == '#') {
                if (row > 0 && map[row-1][col] == '.') {
                    platformPositions.push_back(Vector2f(col * TILE, row * TILE - 48));
                }
            }
        }
    }
    
    // Spawn 3 invisible enemies
    int spawnCount = std::min(3, (int)platformPositions.size());
    
    for (int i = 0; i < spawnCount; i++) {
        int randIndex = rand() % platformPositions.size();
        
        enemies[enemyCount].type = GHOST;
        enemies[enemyCount].width = 48.f;
        enemies[enemyCount].height = 48.f;
        enemies[enemyCount].speed = 0.5f;
        enemies[enemyCount].isCaptured = false;
        enemies[enemyCount].suctionProgress = 0;
        
        enemies[enemyCount].tex.loadFromFile("Data/ghost.png");
        enemies[enemyCount].spr.setTexture(enemies[enemyCount].tex);
        enemies[enemyCount].spr.setScale(1.5f, 1.5f);
        enemies[enemyCount].spr.setColor(Color(255, 255, 255, 100));
        
        enemies[enemyCount].x = platformPositions[randIndex].x;
        enemies[enemyCount].y = platformPositions[randIndex].y;
        enemies[enemyCount].dir = (i % 2 == 0) ? 1 : -1;
        
        platformPositions.erase(platformPositions.begin() + randIndex);
        
        enemyCount++;
    }
}