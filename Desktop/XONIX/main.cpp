#include <iostream>
#include <cstring>
#include <ctime>

#include "include/GameEngine.h"
#include "include/MenuSystem.h"
#include "include/leaderboard.h"
#include "include/Matchmaking.h"
#include "include/Inventory.h"
#include "include/Player.h"
#include "include/Friendsystem.h"
#include "include/utiles.h"
#include "include/loginscreen.h"
#include "include/Themes.h"
#include "include/ThemesSelector.h"
#include "include/savegame.h"
#include "include/LeaderboardGUI.h"
#include "include/LevelSelectionMenu.h"
#include "include/FriendSystemGUI.h"
#include "include/MainMenuGUI.h"
#include "include/Inventory.h"
#include "include/InventoryMenu.h"
#include "include/PowerupDisplay.h"

using namespace std;

// findUserIndex is in utiles.cpp - don't redefine here!

void handleLoadGame(Player& player, Leaderboard& lb, Matchmaking& mm, 
                   Inventory& inv, Themes& themeTree, GameEngine& engine) {
    SaveGameManager sgm;
    
    sgm.displaySaves();
    
    if (sgm.getSaveCount() == 0) {
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
        return;
    }
    
    cout << "\nEnter save number to load (0 to cancel): ";
    int choice;
    cin >> choice;
    
    if (choice <= 0 || choice > sgm.getSaveCount()) {
        cout << "Cancelled.\n";
        return;
    }
    
    const char* saveID = sgm.getSaveIDByIndex(choice - 1);
    if (!saveID) {
        cout << "Invalid save!\n";
        return;
    }
    
    GameState loadedState;
    if (!sgm.loadGame(saveID, loadedState)) {
        cout << "Failed to load game!\n";
        return;
    }
    
    cout << "\n✓ Game loaded successfully!\n";
    cout << "Player: " << loadedState.playerName << "\n";
    cout << "Score: " << loadedState.players[0].score << "\n";
    cout << "Mode: " << (loadedState.isMultiplayer ? "Multiplayer" : "Single Player") << "\n";
    cout << "\nStarting game...\n";
    
    int rc = engine.runGameFromSave(loadedState, &lb, &mm, &inv, &themeTree, player.getThemeID());
    
    if (rc == 100 || rc == -99) {
        return;
    } else if (rc == -1) {
        return;
    }
    
    if (rc > 0) {
        int newScore = player.getScore() + rc;
        player.setScore(newScore);
        player.saveToFile();
        
        lb.addScore(player.getUsername(), newScore);
        lb.saveToFile();
        
        sgm.deleteSave(saveID);
        
        cout << "\n✓ Game completed! Save file removed.\n";
    }
}

int main() {
    srand((unsigned)time(NULL));

    // ------------------ MODULES ------------------
    Leaderboard lb;
    Matchmaking mm(16);
    Inventory inv;
    MenuSystem menu(800, 600);
    GameEngine engine;
    Player player;
    FriendSystem fs;
    Themes themeTree;
  // Prepare a font for SFML GUI
    sf::Font guiFont;
    if (!guiFont.loadFromFile("fonts/arial.ttf"))
    {
        cout << "Warning: GUI font failed to load\n";
    }

    // ------------------ LOAD/INITIALIZE THEMES ------------------
    cout << "Loading themes...\n";
    if (!themeTree.loadFromFile("data/themes.txt")) {
        cout << "Creating default themes..." << endl;
        
        themeTree.insertTheme(0, "Default", "Classic blue and white theme");
        themeTree.insertTheme(1, "Dark Mode", "Sleek dark theme with neon accents");
        themeTree.insertTheme(2, "Ocean", "Deep blue oceanic color palette");
        themeTree.insertTheme(3, "Forest", "Fresh green nature-inspired theme");
        themeTree.insertTheme(4, "Sunset", "Warm orange and purple colors");
        themeTree.insertTheme(5, "Neon", "Bright neon cyberpunk style");
        themeTree.insertTheme(6, "Cherry Blossom", "Soft pink and white theme");
        themeTree.insertTheme(7, "Midnight", "Deep purple and blue night theme");
        
        themeTree.saveToFile("data/themes.txt");
        cout << "Default themes created and saved." << endl;
    } else {
        cout << "Themes loaded successfully!" << endl;
    }

    // ------------------ Load Systems ------------------
    cout << "Loading leaderboard...\n";
    lb.loadFromFile();

    cout << "Loading inventory...\n";
    inv.loadFromFile("data/inventory.txt");

    if (!menu.init("fonts/arial.ttf"))
        cout << "Warning: font not loaded.\n";

    // ------------------ LOGIN (GUI) ------------------
    cout << "\n=== GUI LOGIN SYSTEM ===\n";

    LoginScreen login;
    bool ok = login.runUntilLogin(player);

    if (!ok) {
        cout << "Login cancelled. Exiting.\n";
        return 0;
    }

    string uname = login.getLoggedInUsername();
    cout << "\nWelcome, " << uname << "!\n";

    // Load player data from file
    player.loadFromFile();

    // Sync Player inventory from file
    player.setInventory(inv.getPowerups(uname));

    // Load leaderboard score if exists
    if (player.getScore() > 0)
        lb.addScore(uname, player.getScore());

   int currentThemeID = player.getThemeID();
    ThemeNode* currentTheme = themeTree.searchTheme(currentThemeID);
    if (currentTheme) {
        cout << "🎨 Current Theme: " << currentTheme->name << endl;
    }

    // Create theme colors container for GUI systems

    ThemeColors currentColors;
    if (currentTheme)
        currentColors = currentTheme->colors;


    player.loadFromFile();
    player.setInventory(inv.getPowerups(uname));

    if (player.getScore() > 0)
        lb.addScore(uname, player.getScore());

 
    // ------------------ MAIN MENU ------------------
    int choice;

    do {
        
        choice = menu.showMainMenu(uname);

        // ============================================
        // 1. PLAY GAME
        // ============================================
      if (choice == 1) {
    sf::RenderWindow menuWindow(sf::VideoMode(900, 750), "Play Game");
    sf::Font menuFont;
    menuFont.loadFromFile("fonts/arial.ttf");

    MainMenuGUI playMenu(menuWindow, menuFont);
    int gameChoice = playMenu.run();

    if (gameChoice == 1) {
        // run level selection (already GUI)
        LevelSelectionMenu levelMenu(menuWindow, menuFont);
        int difficultyChoice = levelMenu.run();
        if (difficultyChoice < 0) continue;

        DifficultySettings settings = DifficultySettings::getSettings(difficultyChoice);

        int playerTheme = player.getThemeID();

        int rc = engine.runGame(
            uname.c_str(),
            nullptr,
            false,
            &lb,
            &mm,
            &inv,
            &themeTree,
            playerTheme,
            difficultyChoice
        );

        // … your existing logic (add score, powerups, save inventory)
    }

if (gameChoice == 2) {  // LOAD GAME
    SaveGameManager saveMng;

    std::string saveID = saveMng.getLastSaveForUser(player.getUsername());
    if (saveID.empty()) {

        sf::Text msg("No saved game found for this player!", menuFont, 32);
        msg.setFillColor(sf::Color::Red);
        msg.setPosition(130, 650);

        sf::Clock clock;
        while (clock.getElapsedTime().asSeconds() < 1.2f) {
            menuWindow.clear(sf::Color(30,30,30));
            menuWindow.draw(msg);
            menuWindow.display();
        }

        continue; // stay inside Play Game menu
    }

    GameState gs;
    if (!saveMng.loadGame(saveID.c_str(), gs)) {

        sf::Text msg("Failed to load the save file!", menuFont, 32);
        msg.setFillColor(sf::Color::Red);
        msg.setPosition(150, 650);

        sf::Clock clock;
        while (clock.getElapsedTime().asSeconds() < 1.2f) {
            menuWindow.clear(sf::Color(30,30,30));
            menuWindow.draw(msg);
            menuWindow.display();
        }

        continue;
    }

    // SUCCESS → Load game
    int playerTheme = player.getThemeID();

    int rc = engine.runGame(
        uname.c_str(),
        saveID.c_str(),
        true,
        &lb,
        &mm,
        &inv,
        &themeTree,
        playerTheme,
        gs.captureThreshold[0]
    );

    continue;
}




}


           // ============================================
        // 2. LEADERBOARD
        // ============================================
        else if (choice == 2)
        {
            cout << "\n=== LEADERBOARD (GUI MODE) ===\n";

            // refresh current theme colors (in case the user changed theme)
            ThemeNode *t = themeTree.searchTheme(player.getThemeID());
            if (t)
                currentColors = t->colors;

            // Create a new SFML window for the leaderboard
            sf::RenderWindow lbWindow(sf::VideoMode(900, 750), "Leaderboard");
            LeaderboardGUI gui(lbWindow, guiFont, &lb, &currentColors);

            // Leaderboard render loop
            while (lbWindow.isOpen())
            {
                sf::Event e;
                while (lbWindow.pollEvent(e))
                {

                    if (e.type == sf::Event::Closed)
                        lbWindow.close();

                    if (e.type == sf::Event::MouseWheelScrolled)
                        gui.onMouseWheelScrolled(e.mouseWheelScroll.delta);

                    if (e.type == sf::Event::KeyPressed)
                        gui.onKeyPressed(e.key);

                    // MOUSE CLICK CHECK
                    if (e.type == sf::Event::MouseButtonPressed &&
                        e.mouseButton.button == sf::Mouse::Left)
                    {
                        if (gui.handleClick(e.mouseButton.x, e.mouseButton.y))
                        {
                            lbWindow.close(); // Go BACK
                        }
                    }
                }

                // live theme update
                ThemeNode *ut = themeTree.searchTheme(player.getThemeID());
                if (ut)
                {
                    currentColors = ut->colors;
                    gui.setTheme(&currentColors);
                }

                lbWindow.clear();
                gui.draw();
                lbWindow.display();
            }
        }
        // ============================================
        // 3. MULTIPLAYER
        // ============================================
        else if (choice == 3) {
            cout << "\n=== MULTIPLAYER MATCH ===\n";
            
            sf::RenderWindow levelWindow(sf::VideoMode(900, 750), "Level Selection");
            sf::Font levelFont;
            
            if (!levelFont.loadFromFile("fonts/arial.ttf")) {
                cout << "Error: Could not load font for level selector!\n";
                continue;
            }
            
            LevelSelectionMenu levelMenu(levelWindow, levelFont);
            int difficultyChoice = levelMenu.run();
            
            if (difficultyChoice < 0) {
                cout << "\nLevel selection cancelled.\n";
                continue;
            }
            
            DifficultySettings settings = DifficultySettings::getSettings(difficultyChoice);
            cout << "Difficulty: " << settings.name << endl;

            int idx = findUserIndex(uname.c_str());
            mm.enqueue(idx, player.getScore());

            int playerTheme = player.getThemeID();

            int rc = engine.runGame(
                uname.c_str(), 
                "Player2", 
                true, 
                &lb, 
                &mm, 
                &inv, 
                &themeTree, 
                playerTheme,
                difficultyChoice
            );

            inv.saveToFile("data/inventory.txt");

            if (rc == 100) {
                continue;
            } else if (rc == -99) {
                continue;
            } else if (rc == -1) {
                cout << "\nQuitting game...\n";
                choice = 6;
                continue;
            }

            if (rc > 0) {
                int newScore = player.getScore() + rc;
                player.setScore(newScore);
                
                player.addMatchResult("Player2", rc, rc/2, true);
                player.saveToFile();
                
                lb.addScore(uname, newScore);

                inv.addPowerups(uname, 1);
                player.setInventory(inv.getPowerups(uname));
                inv.saveToFile("data/inventory.txt");

                lb.addScore("Player2", rc / 2);
                lb.saveToFile();

                cout << "\nMultiplayer done. +1 Power-Up earned!\n";
            }
        }

       
        // ============================================
        // 4. FRIEND SYSTEM (GUI)
        // ============================================
        else if (choice == 4)
        {
            cout << "\n=== FRIENDS SYSTEM ===\n";
            cout << "Opening Friends GUI...\n";

            // Create SFML window for friend system
            sf::RenderWindow friendWindow(sf::VideoMode(900, 800), "Friends System");
            sf::Font friendFont;

            if (!friendFont.loadFromFile("fonts/arial.ttf"))
            {
                cout << "Error: Could not load font for friend system!\n";
                cout << "Falling back to text-based menu...\n";

                // Fallback to old text-based menu
                int fChoice;
                cout << "\n=== FRIENDS MENU ===\n";
                cout << "1) View Friends\n";
                cout << "2) Send Friend Request\n";
                cout << "3) View Pending Requests\n";
                cout << "4) Accept Request\n";
                cout << "5) Reject Request\n";
                cout << "6) Mutual Friends\n";
                cout << "7) Back\n";
                cout << "Choice: ";
                cin >> fChoice;

                if (fChoice == 1)
                {
                    fs.showFriends(uname);
                }
                else if (fChoice == 2)
                {
                    string to;
                    cout << "Send request to: ";
                    cin >> to;
                    if (fs.sendFriendRequest(uname, to))
                    {
                        cout << "✓ Friend request sent to " << to << endl;
                    }
                    else
                    {
                        cout << "✗ Failed to send request.\n";
                    }
                }
                else if (fChoice == 3)
                {
                    fs.showPendingRequests(uname);
                }
                else if (fChoice == 4)
                {
                    string req;
                    cout << "Accept request from: ";
                    cin >> req;
                    if (fs.acceptFriendRequest(uname, req))
                    {
                        cout << "✓ You are now friends with " << req << endl;
                        player.loadFriendsFromFile();
                    }
                }
                else if (fChoice == 5)
                {
                    string req;
                    cout << "Reject request from: ";
                    cin >> req;
                    if (fs.rejectFriendRequest(uname, req))
                    {
                        cout << "✓ Request rejected.\n";
                    }
                }
                else if (fChoice == 6)
                {
                    string other;
                    cout << "Enter username: ";
                    cin >> other;
                    fs.showMutualFriends(uname, other);
                }
            }
            else
            {
                // Create GUI friend system
                FriendSystemGUI friendGUI(friendWindow, friendFont, &fs, &player, &themeTree);

                // Set theme to match player's current theme
                friendGUI.setTheme(player.getThemeID());

                // Run the friend system GUI
                int result = friendGUI.run();

                // Reload player data after any changes
                player.loadFriendsFromFile();

                cout << "\nFriend system closed.\n";
            }

        }


        // ============================================
        // 5. INVENTORY & THEMES
        // ============================================
    else if (choice == 5) {

    sf::RenderWindow invWindow(sf::VideoMode(900, 750), "Inventory & Themes");
    sf::Font invFont;
    invFont.loadFromFile("fonts/arial.ttf");

    // Get current theme colors
    int currentThemeID = player.getThemeID();
    ThemeNode* themeNode = themeTree.searchTheme(currentThemeID);
    ThemeColors currentColors;
    if (themeNode) currentColors = themeNode->colors;

    InventoryMenu invMenu(invWindow, invFont, currentColors); // pass theme colors
    int action = invMenu.run();

    if (action == 1) {
        int p = inv.getPowerups(uname);
        PowerupDisplay pd(invWindow, invFont, p);
        pd.run();
    }
    else if (action == 2) {
        ThemeSelector themeSel(invWindow, invFont, &themeTree, &player);
        themeSel.run();
    }
}


        // ============================================
        // 6. EXIT
        // ============================================
        else if (choice == 6) {
            cout << "\nSaving everything...\n";

            player.saveToFile();

            lb.addScore(uname, player.getScore());
            lb.saveToFile();

            inv.saveToFile("data/inventory.txt");

            themeTree.saveToFile("data/themes.txt");

            cout << "\n📊 Final Statistics:\n";
            cout << "   Score: " << player.getScore() << endl;
            cout << "   Power-Ups: " << inv.getPowerups(uname) << endl;
            cout << "   Total Matches: " << player.getTotalMatches() << endl;
            cout << "   Wins: " << player.getTotalWins() << endl;
            cout << "   Losses: " << player.getTotalLosses() << endl;
            
            if (player.getTotalMatches() > 0) {
                float winRate = (float)player.getTotalWins() / player.getTotalMatches() * 100.0f;
                cout << "   Win Rate: " << winRate << "%" << endl;
            }
            
            ThemeNode* finalTheme = themeTree.searchTheme(player.getThemeID());
            if (finalTheme) {
                cout << "   Theme: " << finalTheme->name << endl;
            }

            if (lb.isInLeaderboard(uname))
                cout << "\n🏆 You finished in TOP 10! 🏆\n";

            cout << "\nThank you for playing! Goodbye!\n";
        }

    } while (choice != 6);

    return 0;
}