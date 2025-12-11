#ifndef THEME_COLORS_H
#define THEME_COLORS_H

struct ThemeColors {
    // Background
    int bgR, bgG, bgB;

    // Filled tiles
    int tileR, tileG, tileB;

    // Trail (constructing)
    int trailR, trailG, trailB;

    // Player 1
    int p1R, p1G, p1B;

    // Player 2
    int p2R, p2G, p2B;

    // Enemy
    int enemyR, enemyG, enemyB;

    // UI elements
    int uiR, uiG, uiB;

    ThemeColors() {
        bgR = 240; bgG = 240; bgB = 250;
        tileR = 70; tileG = 130; tileB = 180;
        trailR = 255; trailG = 200; trailB = 100;
        p1R = 255; p1G = 50; p1B = 50;
        p2R = 50; p2G = 255; p2B = 50;
        enemyR = 200; enemyG = 50; enemyB = 200;
        uiR = 70; uiG = 130; uiB = 180;
    }
};

#endif
