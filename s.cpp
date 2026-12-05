#include <iostream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include "movement.h"
#include "level1.h"

using namespace sf;
using namespace std;

int screen_x = 1152;
int screen_y = 896;

void display_level(RenderWindow& window, char** lvl,
                   Sprite& bgSprite,
                   Sprite& blockSprite,
                   Sprite& bridgeSprite,
                   Sprite& crackSprite,
                   Sprite& crackedSprite,
                   Sprite& hazardSprite,
                   Sprite& ladderSprite,
                   Sprite& trussSprite,
                   Sprite& wallSprite,
                   Sprite& truSprite, 
                   Sprite& trusSprite,
                   const int height,
                   const int screen_cols,
                   const int cell_size,
                   int currentScreen)
{
    window.draw(bgSprite);

    int firstCol = currentScreen * screen_cols;

    for (int i = 0; i < height; i++)
    {
        for (int j = firstCol; j < firstCol + screen_cols; j++)
        {
            float px = (j - firstCol) * cell_size;
            float py = i * cell_size;

            char t = lvl[i][j];

            if (t == 'B')
            {
                blockSprite.setPosition(px, py);
                window.draw(blockSprite);
            }
            else if (t == 'P')
            {
                bridgeSprite.setPosition(px, py);
                window.draw(bridgeSprite);
            }
            else if (t == 'C')
            {
                crackSprite.setPosition(px, py);
                window.draw(crackSprite);
            }
            else if (t == 'J')
            {
                crackedSprite.setPosition(px, py);
                window.draw(crackedSprite);
            }
            else if (t == 'H')
            {
                hazardSprite.setPosition(px, py);
                window.draw(hazardSprite);
            }
            else if (t == 'L')
            {
                ladderSprite.setPosition(px, py);
                window.draw(ladderSprite);
            }
            else if (t == 'T')
            {
                trussSprite.setPosition(px, py);
                window.draw(trussSprite);
            }
            else if (t == '#')
            {
                wallSprite.setPosition(px, py);
                window.draw(wallSprite);
            }
            else if (t == 'I')
{
    truSprite.setPosition(px, py);
    window.draw(truSprite);
}
else if (t == 'E')
{
    trusSprite.setPosition(px, py);
    window.draw(trusSprite);
}
        }
    }
}

void player_gravity(char** lvl, float& offset_y, float& velocityY, bool& onGround, const float& gravity, float& terminal_Velocity, float& player_x, float& player_y, const int cell_size, int& Pheight, int& Pwidth, const int height, bool isLadder)
{
    if (isLadder) return;
    offset_y = player_y + velocityY;

    int left_col = (int)(player_x + 2) / cell_size;
    int mid_col = (int)(player_x + Pwidth / 2) / cell_size;
    int right_col = (int)(player_x + Pwidth - 2) / cell_size;

    // 1. Moving UPWARD (Jumping)
    if (velocityY < 0)
    {
        onGround = false;
        if (offset_y <= 0)
        {
            player_y = 0;
            velocityY = 0;
            return;
        }

        int top_row = (int)offset_y / cell_size;
        if (isSolid(lvl[top_row][left_col]) || isSolid(lvl[top_row][mid_col]) || isSolid(lvl[top_row][right_col]))
        {
            player_y = (top_row + 1) * cell_size;
            velocityY = 0;
        }
        else
        {
            player_y = offset_y;
        }
    }
    // 2. Moving DOWNWARD (Falling or Standing)
    else
    {
        int bottom_row = (int)(offset_y + Pheight) / cell_size;

        if (bottom_row < height &&
            (isSolid(lvl[bottom_row][left_col]) || isSolid(lvl[bottom_row][mid_col]) || isSolid(lvl[bottom_row][right_col])))
        {
            onGround = true;
            velocityY = 0;
            player_y = (bottom_row * cell_size) - Pheight;
        }
        else
        {
            player_y = offset_y;
            onGround = false;
        }
    }

    if (!onGround)
    {
        velocityY += gravity;
        if (velocityY >= terminal_Velocity) velocityY = terminal_Velocity;
    }
}


void wait_seconds(RenderWindow& window, float secs)
{
    Clock clk;
    Event e;
    while (clk.getElapsedTime().asSeconds() < secs && window.isOpen())
    {
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed) window.close();
        }
        sf::sleep(sf::milliseconds(10));
    }
}

int main()
{
    RenderWindow window(VideoMode(screen_x, screen_y), "VICE: Project Doom", Style::Resize);
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);

const int cell_size = 64;
const int height = 14;
const int screen_cols = 18;
const int total_screens = 14;
const int width = screen_cols * total_screens;
const int screen_width = screen_cols * cell_size;
int currentScreen = 0;

    char** lvl = new char*[height];
    for (int i = 0; i < height; i++)
        lvl[i] = new char[width];
        read_stage_file("level1.txt", lvl, height, width);

    // Backgrounds
    Texture bgTex, bgTex2;
    Sprite bgSprite;
    bgTex.loadFromFile("Data/bg.png");
    bgTex2.loadFromFile("Data/bg2.png");
    bgSprite.setTexture(bgTex);
    bgSprite.setPosition(0, 0);

    Font font;
    font.loadFromFile("Data/font.ttf");

    // Tile Textures & Sprites
    // Tile Textures & Sprites
Texture blockTexture, bridgeTexture, crackTexture;
Texture crackedTexture, hazardTexture, ladderTexture;
Texture trussTexture, wallTexture;
Texture truTexture, trusTexture;

Sprite blockSprite, bridgeSprite, crackSprite;
Sprite crackedSprite, hazardSprite, ladderSprite;
Sprite trussSprite, wallSprite;
Sprite truSprite, trusSprite;

blockTexture.loadFromFile("Assets/Sprites/block1.png");
bridgeTexture.loadFromFile("Assets/Sprites/bridge.png");
crackTexture.loadFromFile("Assets/Sprites/crack.png");
crackedTexture.loadFromFile("Assets/Sprites/cracked.png");
hazardTexture.loadFromFile("Assets/Sprites/hazard.png");
ladderTexture.loadFromFile("Assets/Sprites/ladder.png");
trussTexture.loadFromFile("Assets/Sprites/truss.png");
truTexture.loadFromFile("Assets/Sprites/tru.png");
trusTexture.loadFromFile("Assets/Sprites/trus.png");


// Temporary wall appearance: reuse the block sprite.
wallTexture.loadFromFile("Assets/Sprites/block1.png");

blockSprite.setTexture(blockTexture);
bridgeSprite.setTexture(bridgeTexture);
crackSprite.setTexture(crackTexture);
crackedSprite.setTexture(crackedTexture);
hazardSprite.setTexture(hazardTexture);
ladderSprite.setTexture(ladderTexture);
trussSprite.setTexture(trussTexture);
wallSprite.setTexture(wallTexture);
truSprite.setTexture(truTexture);
trusSprite.setTexture(trusTexture);

    // Music
    Music lvlMusic;
    lvlMusic.openFromFile("Data/mus.ogg");
    lvlMusic.setVolume(20);
    lvlMusic.play();
    lvlMusic.setLoop(true);

    // Player data
    float player_x = 20;
    float player_y = 736;
    float player_speed = 6.0f;
    float player_scale = 3.0f;
    float jump_strength = 20.0f;
    const float gravity = 1.0f;

    Texture PlayerTexture, PlayerDuckTexture;
    Sprite PlayerSprite;
    bool onGround = false;
    bool isLadder = false;
    float climb_speed = 4.0f;

    float offset_y = 0;
    float velocityY = 0;
    float terminal_Velocity = 20;

    int PlayerHeight = 96;
    int PlayerWidth = 54;
    int duckHeight = 48;
    int normal_height = 96;

    PlayerTexture.loadFromFile("Data/player.png");
    PlayerDuckTexture.loadFromFile("Data/player_duck.png");
    PlayerSprite.setTexture(PlayerTexture);
    PlayerSprite.setScale(player_scale, player_scale);
    PlayerSprite.setPosition(player_x, player_y);

     

    window.setView(window.getDefaultView());
    window.clear();
  display_level(window, lvl, bgSprite,
              blockSprite, bridgeSprite, crackSprite,
              crackedSprite, hazardSprite, ladderSprite,
              trussSprite, wallSprite,truSprite, trusSprite,
              height, screen_cols, cell_size, currentScreen);
    window.draw(PlayerSprite);
    window.display();
    wait_seconds(window, 3.0f);

    // Second Screen ("LEVEL 1")
    bgSprite.setTexture(bgTex2, true);
    bgSprite.setScale((float)screen_x / bgTex2.getSize().x, (float)screen_y / bgTex2.getSize().y);
    bgSprite.setPosition(0, 0);

    player_x = 20;
    player_y = 736;
    PlayerSprite.setPosition(player_x, player_y);

    Text levelText;
    levelText.setFont(font);
    levelText.setString("LEVEL 1");
    levelText.setCharacterSize(160);
    levelText.setFillColor(Color::Green);
    levelText.setOutlineColor(Color::Black);
    levelText.setOutlineThickness(8);
    levelText.setStyle(Text::Bold | Text::Italic);
    FloatRect tb = levelText.getLocalBounds();
    levelText.setOrigin(tb.left + tb.width / 2.0f, tb.top + tb.height / 2.0f);
    levelText.setPosition(screen_x / 2.0f, screen_y / 2.0f);

    window.clear();
   display_level(window, lvl, bgSprite,
              blockSprite, bridgeSprite, crackSprite,
              crackedSprite, hazardSprite, ladderSprite,
              trussSprite, wallSprite,truSprite, trusSprite,
              height, screen_cols, cell_size, currentScreen);
    window.draw(PlayerSprite);
    window.draw(levelText);
    window.display();
    wait_seconds(window, 3.0f);


    Event ev;

    // Main loop
    while (window.isOpen())
    {
        while (window.pollEvent(ev))
        {
            if (ev.type == Event::Closed) window.close();
        }
        if (Keyboard::isKeyPressed(Keyboard::Escape)) window.close();

        window.clear();
        
        
        // Player movement & physics
        handle_up(lvl, player_x, player_y, velocityY, onGround, isLadder, jump_strength, climb_speed, cell_size, PlayerHeight, PlayerWidth, height);
        handle_down(lvl, player_x, player_y, velocityY, PlayerHeight, normal_height, duckHeight, PlayerWidth, cell_size, height, onGround, isLadder, climb_speed, PlayerSprite, PlayerTexture, PlayerDuckTexture);
        player_movement(lvl, player_x, player_y, player_speed, cell_size, PlayerHeight, PlayerWidth, width, height, PlayerSprite, player_scale, duckHeight);
        player_gravity(lvl, offset_y, velocityY, onGround, gravity, terminal_Velocity, player_x, player_y, cell_size, PlayerHeight, PlayerWidth, height, isLadder);
        currentScreen = (int)player_x / screen_width;

if (currentScreen >= total_screens)
    currentScreen = total_screens - 1;

if (currentScreen < 0)
    currentScreen = 0;

        // Respawn if player falls off screen
        if (player_y > screen_y)
        {
            player_x = 20;
            player_y = 736;
            velocityY = 0;
            isLadder = false;
        }

        window.clear();
   display_level(window, lvl, bgSprite,
              blockSprite, bridgeSprite, crackSprite,
              crackedSprite, hazardSprite, ladderSprite,
              trussSprite, wallSprite,truSprite, trusSprite,
              height, screen_cols, cell_size, currentScreen);
      PlayerSprite.setPosition(
    player_x - currentScreen * screen_width,
    player_y
);
        window.draw(PlayerSprite);
        window.display();
    }

    lvlMusic.stop();

    for (int i = 0; i < height; i++)
        delete[] lvl[i];
    delete[] lvl;

    return 0;
}

