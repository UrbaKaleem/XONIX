#ifndef THEME_NODE_H
#define THEME_NODE_H
#include "../include/ThemeColors.h"
#include <string>
using namespace std;


struct ThemeNode {
    int id;
    string name;
    string desc;
    ThemeColors colors;  // ADD THIS LINE
    int height;
    ThemeNode* left;
    ThemeNode* right;
    
    ThemeNode(int i, const string& n, const string& d) 
        : id(i), name(n), desc(d), height(1), left(nullptr), right(nullptr) {
        setColorsByID(i);  // ADD THIS LINE
    }
    
    // ADD THIS ENTIRE METHOD
    void setColorsByID(int themeID) {
        switch(themeID) {
            case 0: // Default
                colors.bgR = 240; colors.bgG = 240; colors.bgB = 250;
                colors.tileR = 70; colors.tileG = 130; colors.tileB = 180;
                colors.trailR = 255; colors.trailG = 200; colors.trailB = 100;
                colors.p1R = 255; colors.p1G = 50; colors.p1B = 50;
                colors.p2R = 50; colors.p2G = 255; colors.p2B = 50;
                colors.enemyR = 200; colors.enemyG = 50; colors.enemyB = 200;
                colors.uiR = 70; colors.uiG = 130; colors.uiB = 180;
                break;
                
            case 1: // Dark Mode
                colors.bgR = 25; colors.bgG = 25; colors.bgB = 35;
                colors.tileR = 45; colors.tileG = 45; colors.tileB = 60;
                colors.trailR = 0; colors.trailG = 255; colors.trailB = 255;
                colors.p1R = 255; colors.p1G = 0; colors.p1B = 100;
                colors.p2R = 0; colors.p2G = 255; colors.p2B = 150;
                colors.enemyR = 255; colors.enemyG = 50; colors.enemyB = 255;
                colors.uiR = 100; colors.uiG = 100; colors.uiB = 150;
                break;
                
            case 2: // Ocean
                colors.bgR = 180; colors.bgG = 220; colors.bgB = 240;
                colors.tileR = 30; colors.tileG = 90; colors.tileB = 140;
                colors.trailR = 100; colors.trailG = 200; colors.trailB = 255;
                colors.p1R = 255; colors.p1G = 100; colors.p1B = 50;
                colors.p2R = 255; colors.p2G = 200; colors.p2B = 50;
                colors.enemyR = 150; colors.enemyG = 50; colors.enemyB = 150;
                colors.uiR = 30; colors.uiG = 90; colors.uiB = 140;
                break;
                
            case 3: // Forest
                colors.bgR = 220; colors.bgG = 240; colors.bgB = 220;
                colors.tileR = 50; colors.tileG = 120; colors.tileB = 50;
                colors.trailR = 150; colors.trailG = 220; colors.trailB = 100;
                colors.p1R = 180; colors.p1G = 50; colors.p1B = 50;
                colors.p2R = 50; colors.p2G = 100; colors.p2B = 180;
                colors.enemyR = 120; colors.enemyG = 80; colors.enemyB = 50;
                colors.uiR = 50; colors.uiG = 120; colors.uiB = 50;
                break;
                
            case 4: // Sunset
                colors.bgR = 255; colors.bgG = 230; colors.bgB = 200;
                colors.tileR = 200; colors.tileG = 80; colors.tileB = 80;
                colors.trailR = 255; colors.trailG = 180; colors.trailB = 100;
                colors.p1R = 255; colors.p1G = 50; colors.p1B = 100;
                colors.p2R = 150; colors.p2G = 50; colors.p2B = 200;
                colors.enemyR = 100; colors.enemyG = 50; colors.enemyB = 150;
                colors.uiR = 200; colors.uiG = 80; colors.uiB = 80;
                break;
                
            case 5: // Neon
                colors.bgR = 15; colors.bgG = 15; colors.bgB = 25;
                colors.tileR = 50; colors.tileG = 50; colors.tileB = 70;
                colors.trailR = 0; colors.trailG = 255; colors.trailB = 255;
                colors.p1R = 255; colors.p1G = 0; colors.p1B = 255;
                colors.p2R = 0; colors.p2G = 255; colors.p2B = 0;
                colors.enemyR = 255; colors.enemyG = 255; colors.enemyB = 0;
                colors.uiR = 255; colors.uiG = 0; colors.uiB = 255;
                break;
                
            case 6: // Cherry Blossom
                colors.bgR = 255; colors.bgG = 240; colors.bgB = 245;
                colors.tileR = 255; colors.tileG = 192; colors.tileB = 203;
                colors.trailR = 255; colors.trailG = 220; colors.trailB = 230;
                colors.p1R = 255; colors.p1G = 100; colors.p1B = 150;
                colors.p2R = 200; colors.p2G = 100; colors.p2B = 200;
                colors.enemyR = 150; colors.enemyG = 100; colors.enemyB = 150;
                colors.uiR = 255; colors.uiG = 150; colors.uiB = 180;
                break;
                
            case 7: // Midnight
                colors.bgR = 20; colors.bgG = 20; colors.bgB = 40;
                colors.tileR = 40; colors.tileG = 40; colors.tileB = 80;
                colors.trailR = 100; colors.trailG = 100; colors.trailB = 200;
                colors.p1R = 150; colors.p1G = 150; colors.p1B = 255;
                colors.p2R = 200; colors.p2G = 150; colors.p2B = 255;
                colors.enemyR = 180; colors.enemyG = 100; colors.enemyB = 255;
                colors.uiR = 100; colors.uiG = 100; colors.uiB = 180;
                break;
                
            default:
                // Use case 0 colors
                colors.bgR = 240; colors.bgG = 240; colors.bgB = 250;
                colors.tileR = 70; colors.tileG = 130; colors.tileB = 180;
                colors.trailR = 255; colors.trailG = 200; colors.trailB = 100;
                colors.p1R = 255; colors.p1G = 50; colors.p1B = 50;
                colors.p2R = 50; colors.p2G = 255; colors.p2B = 50;
                colors.enemyR = 200; colors.enemyG = 50; colors.enemyB = 200;
                colors.uiR = 70; colors.uiG = 130; colors.uiB = 180;
                break;
        }
    }
};
#endif


