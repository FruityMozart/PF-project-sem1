#ifndef LEVEL1_H
#define LEVEL1_H

#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <algorithm>
using namespace sf;
using namespace std;

const int L1_SCREENS = 3; // 3 flip-screens for the Construction Site
const int L1_ROWS = 14;
const int L1_COLS = 18;

// 3 Flip-Screens designed after the Construction Site scaffolding
const char L1_MAPS[L1_SCREENS][L1_ROWS][L1_COLS + 1] = {
    // SCREEN 0: Entry scaffolding, vertical pillars, first ladder & crumbling bridge
    {
        "                  ",
        "                  ",
        "                  ",
        "                  ",
        "      ######      ",
        "      H    V      ",
        "      H    V      ",
        "   ####    ####   ",
        "   V          H   ",
        "   V          H   ",
        "####   CCCC   ####",
        "                  ",
        "                  ",
        "######      ######"
    },
    // SCREEN 1: Multi-tier girders, crumbling gaps, and double ladders
    {
        "                  ",
        "                  ",
        "                  ",
        "   #####  #####   ",
        "   H          V   ",
        "   H          V   ",
        "####   CCCC   ####",
        "       V          ",
        "       V   ####   ",
        "   #####   H      ",
        "   H       H      ",
        "   H       H      ",
        "   H              ",
        "######  CC  ######"
    },
    // SCREEN 2: High-rise crane section & exit platform
    {
        "                  ",
        "                  ",
        "            ######",
        "            H    V",
        "      CCCC  H    V",
        "            H    V",
        "   ####     ######",
        "   H              ",
        "   H   ####       ",
        "   H   V          ",
        "####   V   CCCC   ",
        "       V          ",
        "       V          ",
        "###### V    ######"
    }
};

// Crumbling girder tracking
struct CrumbleTile {
    int row, col;
    float timer;     // Counts down when player stands on it
    bool triggered;
    bool broken;
};

// Enemy types: 0 = Spiked Crawler (4), 1 = Blue Jumper (5), 2 = Flying Insect (6)
struct Enemy {
    int type;
    float x, y;
    float vx, vy;
    int width, height;
    bool active;
    bool onGround;
    float actionTimer;
};

struct Level1State {
    int currentScreen = 0;

    // Textures & Sprites for Level 1 specific tiles and background
    Texture bgTex, hGirderTex, vGirderTex, crumbleTex, ladderTex;
    Sprite bgSprite, hGirderSprite, vGirderSprite, crumbleSprite, ladderSprite;

    // Enemy textures & sprites
    Texture crawlerTex, jumperTex, insectTex;
    Sprite enemySprite;

    // Crumbling blocks on current screen
    CrumbleTile crumbles[30];
    int crumbleCount = 0;

    // 15 Sequential + Randomly Ordered Enemies
    int spawnQueue[15];
    int nextSpawnIndex = 0;
    float spawnCooldown = 2.0f;
    Enemy enemies[15];

    void init() {
        srand((unsigned)time(0));

        // Load Level 1 Background & Tiles (falls back cleanly if using shared textures)
        if (bgTex.loadFromFile("Data/bg_level1.png")) bgSprite.setTexture(bgTex);
        if (hGirderTex.loadFromFile("Data/block1.png")) hGirderSprite.setTexture(hGirderTex);
        if (!vGirderTex.loadFromFile("Data/v_girder.png")) vGirderTex = hGirderTex;
        vGirderSprite.setTexture(vGirderTex);

        if (!crumbleTex.loadFromFile("Data/crumble.png")) crumbleTex = hGirderTex;
        crumbleSprite.setTexture(crumbleTex);
        crumbleSprite.setColor(Color(255, 180, 140)); // Tinted orange/rusty to distinguish crumbling girders

        if (ladderTex.loadFromFile("Data/ladder.png")) ladderSprite.setTexture(ladderTex);

        // Load Enemy Textures (using placeholder colors if sprites aren't ready yet)
        crawlerTex.loadFromFile("Data/crawler.png");
        jumperTex.loadFromFile("Data/jumper.png");
        insectTex.loadFromFile("Data/insect.png");

        setupEnemyQueue();
    }

    // Builds the exact pool (4 crawlers, 5 blue jumpers, 6 insects) and randomizes their spawn order
    void setupEnemyQueue() {
        int idx = 0;
        for (int i = 0; i < 4; i++) spawnQueue[idx++] = 0; // 4 Spiked Crawlers
        for (int i = 0; i < 5; i++) spawnQueue[idx++] = 1; // 5 Blue Jumping Enemies
        for (int i = 0; i < 6; i++) spawnQueue[idx++] = 2; // 6 Flying Insects

        // Fisher-Yates shuffle for random sequential order on each game iteration
        for (int i = 14; i > 0; i--) {
            int j = rand() % (i + 1);
            swap(spawnQueue[i], spawnQueue[j]);
        }

        nextSpawnIndex = 0;
        spawnCooldown = 1.5f;
        for (int i = 0; i < 15; i++) enemies[i].active = false;
    }

    // Loads a screen into lvl[][] and registers its crumbling girders
    void loadScreen(int screenIdx, char lvl[][18]) {
        currentScreen = screenIdx;
        crumbleCount = 0;

        for (int r = 0; r < L1_ROWS; r++) {
            for (int c = 0; c < L1_COLS; c++) {
                char tile = L1_MAPS[screenIdx][r][c];
                lvl[r][c] = tile;

                if (tile == 'C' && crumbleCount < 30) {
                    crumbles[crumbleCount++] = { r, c, 0.55f, false, false };
                }
            }
        }

        // Clear active enemies on screen transition so new ones spawn cleanly
        for (int i = 0; i < 15; i++) enemies[i].active = false;
    }

    // Flip screen when player reaches the right or left edge
    void checkScreenFlip(float& player_x, float& player_y, char lvl[][18], int Pwidth, int cell_size) {
        int screenWidth = L1_COLS * cell_size;

        // Flip to NEXT screen (Right edge)
        if (player_x + Pwidth >= screenWidth - 4) {
            if (currentScreen < L1_SCREENS - 1) {
                loadScreen(currentScreen + 1, lvl);
                player_x = 16.0f; // Appear on left side of next screen
            } else {
                player_x = screenWidth - Pwidth - 4; // End of Level 1
            }
        }
        // Flip to PREVIOUS screen (Left edge)
        else if (player_x <= 4 && currentScreen > 0) {
            loadScreen(currentScreen - 1, lvl);
            player_x = screenWidth - Pwidth - 16.0f; // Appear on right side of previous screen
        }
    }

    // Updates crumbling girders when stood on
    void updateCrumbles(char lvl[][18], float player_x, float player_y, int Pwidth, int Pheight, bool onGround, int cell_size, float dt) {
        int foot_row = (int)(player_y + Pheight + 2) / cell_size;
        int left_col = max(0, (int)(player_x + 4) / cell_size);
        int right_col = min(L1_COLS - 1, (int)(player_x + Pwidth - 4) / cell_size);

        for (int i = 0; i < crumbleCount; i++) {
            if (crumbles[i].broken) continue;

            // Trigger crumble if player is standing on this tile
            if (onGround && foot_row == crumbles[i].row &&
               (crumbles[i].col == left_col || crumbles[i].col == right_col)) {
                crumbles[i].triggered = true;
            }

            if (crumbles[i].triggered) {
                crumbles[i].timer -= dt;
                if (crumbles[i].timer <= 0.0f) {
                    crumbles[i].broken = true;
                    lvl[crumbles[i].row][crumbles[i].col] = ' '; // Remove solid collision
                }
            }
        }
    }

    // Spawns the 15 enemies one-by-one in their shuffled order
    void updateEnemies(char lvl[][18], float player_x, float player_y, int cell_size, float dt) {
        spawnCooldown -= dt;
        if (spawnCooldown <= 0.0f && nextSpawnIndex < 15) {
            int type = spawnQueue[nextSpawnIndex];
            Enemy& e = enemies[nextSpawnIndex];
            e.type = type;
            e.active = true;
            e.onGround = false;
            e.actionTimer = 1.0f;

            // Spawn from right edge (or left if player is far right)
            bool spawnRight = (player_x < 600);
            e.x = spawnRight ? (L1_COLS - 1) * cell_size : 16.0f;

            if (type == 0) { // Spiked Crawler (ground patrol)
                e.width = 48; e.height = 36;
                e.y = 12 * cell_size;
                e.vx = spawnRight ? -2.2f : 2.2f;
                e.vy = 0;
            } else if (type == 1) { // Blue Jumping Enemy
                e.width = 48; e.height = 64;
                e.y = 11 * cell_size;
                e.vx = spawnRight ? -3.0f : 3.0f;
                e.vy = -12.0f;
            } else { // Flying Insect (sine-wave flight at player height)
                e.width = 48; e.height = 36;
                e.y = max(64.0f, min(650.0f, player_y - 40.0f));
                e.vx = spawnRight ? -4.0f : 4.0f;
                e.vy = 0;
            }

            nextSpawnIndex++;
            spawnCooldown = 2.5f; // Delay before next sequential enemy spawns
        }

        // Move active enemies
        for (int i = 0; i < nextSpawnIndex; i++) {
            Enemy& e = enemies[i];
            if (!e.active) continue;

            if (e.type == 0) { // Spiked Crawler: turns around at edges or walls
                e.x += e.vx;
                int front_col = (int)(e.vx > 0 ? e.x + e.width : e.x) / cell_size;
                int foot_row = min(13, (int)(e.y + e.height + 2) / cell_size);
                int body_row = min(13, (int)(e.y + e.height / 2) / cell_size);

                if (front_col <= 0 || front_col >= L1_COLS - 1 ||
                    lvl[body_row][front_col] == '#' || lvl[body_row][front_col] == 'V' ||
                    lvl[foot_row][front_col] == ' ') {
                    e.vx = -e.vx;
                }
            }
            else if (e.type == 1) { // Blue Jumper: leaps periodically toward player
                e.x += e.vx;
                e.y += e.vy;
                e.vy += 0.8f; // Gravity

                int foot_row = min(13, (int)(e.y + e.height) / cell_size);
