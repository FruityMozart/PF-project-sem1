#include <iostream>
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include "movement.h"
#include "level1.h"
#include "powerups.h"

using namespace sf;
using namespace std;

int screen_x = 1136;
int screen_y = 896;


void display_level(RenderWindow& window, char lvl[][100], Texture& bgTex, Sprite& bgSprite, Texture& blockTexture, Sprite& blockSprite, Sprite& ladderSprite, const int height, const int width, const int cell_size, bool bridgeMode)
{
    window.draw(bgSprite);

    for (int i = 0; i < height; i += 1)
    {
        for (int j = 0; j < width; j += 1)
        {
            if (lvl[i][j] == '#' && !bridgeMode)
            {
                blockSprite.setPosition(j * cell_size, i * cell_size);
                window.draw(blockSprite);
            }
            else if (lvl[i][j] == '#' && bridgeMode)
            {
              float x = j * cell_size, y = i * cell_size;
              RectangleShape r;

             // top beam + highlight
             r.setSize(Vector2f(cell_size, 20)); r.setPosition(x, y); r.setFillColor(Color(230, 70, 10)); window.draw(r);
             r.setSize(Vector2f(cell_size, 4)); r.setFillColor(Color(255, 150, 60)); window.draw(r);

             // dark gap between the two beams
             r.setSize(Vector2f(cell_size, 4)); r.setPosition(x, y + 20); r.setFillColor(Color(30, 5, 0)); window.draw(r);

            // lower beam + shadow
            r.setSize(Vector2f(cell_size, 11)); r.setPosition(x, y + 24); r.setFillColor(Color(200, 55, 10)); window.draw(r);
            r.setSize(Vector2f(cell_size, 3)); r.setPosition(x, y + 35); r.setFillColor(Color(100, 25, 5)); window.draw(r);

            // rivets
            r.setSize(Vector2f(4, 4)); r.setFillColor(Color(60, 10, 0));
            r.setPosition(x + 8, y + 10); window.draw(r);
            r.setPosition(x + 44, y + 10); window.draw(r);

            // vertical support post going down
            if (j % 2 == 0)
            {
              r.setSize(Vector2f(14, height * cell_size - y - 38)); r.setPosition(x + 25, y + 38);
              r.setFillColor(Color(200, 55, 10)); window.draw(r);
              r.setSize(Vector2f(4, height * cell_size - y - 38));
              r.setFillColor(Color(255, 150, 60)); window.draw(r);
          }
            // diagonal brace
            else
            {
              r.setSize(Vector2f(60, 8)); r.setPosition(x, y + 38); r.setRotation(40);
              r.setFillColor(Color(180, 45, 8)); window.draw(r);
              r.setRotation(0);
          }
      }
            else if (lvl[i][j] == 'H') 
            {
              ladderSprite.setPosition(j * cell_size, i * cell_size);
               window.draw(ladderSprite);
             }
        }
    }
}

void player_gravity(char lvl[][100], float& offset_y, float& velocityY, bool& onGround, const float& gravity, float& terminal_Velocity, float& player_x, float& player_y, const int cell_size, int& Pheight, int& Pwidth, const int height,bool isLadder)
{   if (isLadder) return;
    offset_y = player_y + velocityY;

    int left_col = (int)(player_x + 2) / cell_size;
    int mid_col = (int)(player_x + Pwidth / 2) / cell_size;
    int right_col = (int)(player_x + Pwidth - 2) / cell_size;

    // 1. Moving UPWARD (Jumping)
    if (velocityY < 0)
    {
        onGround = false;

        // Prevent jumping above the top of the screen
        if (offset_y <= 0)
        {
            player_y = 0;
            velocityY = 0;
            return;
        }

        int top_row = (int)offset_y / cell_size;
        if (lvl[top_row][left_col] == '#' || lvl[top_row][mid_col] == '#' || lvl[top_row][right_col] == '#')
        {
            // Hit head on ceiling block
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
            (lvl[bottom_row][left_col] == '#' || lvl[bottom_row][mid_col] == '#' || lvl[bottom_row][right_col] == '#'))
        {
            onGround = true;
            velocityY = 0;
            // Snap cleanly onto the top of the floor/platform
            player_y = (bottom_row * cell_size) - Pheight;
        }
        else
        {
            player_y = offset_y;
            onGround = false;
        }
    }

    // Apply gravity while in the air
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
    RenderWindow window(VideoMode(screen_x, screen_y), "VICE: Project Doom", Style::Close);
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);

    // Level specifics
    const int cell_size = 64;
    const int height = 14;
    const int width = LVL1_WIDTH;
    char lvl[height][width];
    init_level1(lvl, height);
    
    View camera(FloatRect(0, 0, screen_x, screen_y));

    // Level and background textures and sprites
    Texture bgTex;
    Sprite bgSprite;
    Texture blockTexture;
    Sprite blockSprite;

    bgTex.loadFromFile("Data/bg.png");
    bgSprite.setTexture(bgTex);
    bgSprite.setPosition(0, 0);
    
     Texture bgTex2;
    bgTex2.loadFromFile("Data/bg2.png");
    bool bgChanged = false;
    bool bridgeMode = false;
    Clock gameClock;

    Font font;
    font.loadFromFile("Data/font.ttf");

    blockTexture.loadFromFile("Data/block1.png");
    blockSprite.setTexture(blockTexture);

    // Music initialisation
    Music lvlMusic;
    lvlMusic.openFromFile("Data/mus.ogg");
    lvlMusic.setVolume(20);
    lvlMusic.play();
    lvlMusic.setLoop(true);

    // Player data
    float player_x = 780;
    float player_y = 736;
    float player_speed = 6.0f;
    float player_scale = 3.0f;
    float jump_strength = 20.0f; // Increase or decrease to change jump height

    const float gravity = 1;

    Texture PlayerTexture;
    Texture PlayerDuckTexture;
    Sprite PlayerSprite;

    bool onGround = false;
    
    bool isLadder = false;
    float climb_speed = 4.0f;

    Texture ladderTexture;
    Sprite ladderSprite;
    ladderTexture.loadFromFile("Data/ladder.png");
    ladderSprite.setTexture(ladderTexture);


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

    // Creating and initializing level array
    for (int i = 0; i < height; i += 1)
    {
        for (int j = 0; j < width; j += 1)
        {
            lvl[i][j] = ' ';
        }
    }

    // Bottom floor (row 13)
    for (int j = 0; j < width; j += 1)
    {
        lvl[13][j] = '#';
    }
    for (int i = 8; i <= 12; i++)
    {
    lvl[i][5] = 'H';
    }

// health bar code
int health = 100;
int max_health = 100;

Texture bar_back_texture;
bar_back_texture.loadFromFile("Data/bar_back.png");
Sprite bar_back_sprite;
bar_back_sprite.setTexture(bar_back_texture);
bar_back_sprite.setPosition(20, 20);

Texture bar_fill_texture;
bar_fill_texture.loadFromFile("Data/bar_fill.png");
Sprite bar_fill_sprite;
bar_fill_sprite.setTexture(bar_fill_texture);
bar_fill_sprite.setPosition(20, 20);

int full_bar_width = bar_back_texture.getSize().x;
int full_bar_height = bar_back_texture.getSize().y;

// Power-ups testing
Clock health_spawn_timer;
bool health_pickup_active = false;
    // code for random position
    srand(time(0));
    float health_x = 0;
    float health_y = 0;

    // health_spawn sprite
    Texture health_pickup_texture;
    if (!health_pickup_texture.loadFromFile("Data/health_spawn.png")) 
    { cout << "LOAD FAILED" << endl; }
    Sprite health_pickup_sprite;
    health_pickup_sprite.setTexture(health_pickup_texture);
    


Event ev;


  
window.setView(window.getDefaultView());
bgSprite.setPosition(0, 0);
PlayerSprite.setPosition(player_x, player_y);

// First view 
window.clear();
display_level(window, lvl, bgTex, bgSprite, blockTexture, blockSprite, ladderSprite, height, width, cell_size, bridgeMode);
window.draw(PlayerSprite);
window.display();
wait_seconds(window, 3.0f);

// Change to new background
bgSprite.setTexture(bgTex2, true);
bgSprite.setScale((float)screen_x / bgTex2.getSize().x, (float)screen_y / bgTex2.getSize().y);
bgSprite.setPosition(0, 0);
bgChanged = true;
generate_bridges(lvl, height, (unsigned int)gameClock.getElapsedTime().asMicroseconds());
bridgeMode = true;
player_y = 672;
PlayerSprite.setPosition(player_x, player_y);
// Show LEVEL 1 in the middle of the new background for 3 seconds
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
display_level(window, lvl, bgTex, bgSprite, blockTexture, blockSprite, ladderSprite, height, width, cell_size, bridgeMode);
window.draw(PlayerSprite);
window.draw(levelText);
window.display();
wait_seconds(window, 3.0f);

    // Main loop
    while (window.isOpen())
    {
        while (window.pollEvent(ev))
        {
            if (ev.type == Event::Closed)
            {
                window.close();
            }
        }

        // Pressing escape to close
        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }
       update_camera(window, camera, bgSprite, bgTex2, bgChanged, player_x, PlayerWidth, screen_x, screen_y, cell_size);


        window.clear();
       display_level(window, lvl, bgTex, bgSprite, blockTexture, blockSprite, ladderSprite, height, width, cell_size, bridgeMode);


        // Call movement and jump from movement.h
        handle_up(lvl, player_x, player_y, velocityY, onGround, isLadder, jump_strength, climb_speed, cell_size, PlayerHeight, PlayerWidth);
        handle_down(lvl, player_x, player_y, velocityY, PlayerHeight, normal_height, duckHeight, PlayerWidth, cell_size, height, onGround, isLadder, climb_speed, PlayerSprite, PlayerTexture, PlayerDuckTexture);
        player_movement(lvl, player_x, player_y, player_speed, cell_size, PlayerHeight, PlayerWidth, width, height, PlayerSprite, player_scale,duckHeight);
        player_gravity(lvl, offset_y, velocityY, onGround, gravity, terminal_Velocity, player_x, player_y, cell_size, PlayerHeight, PlayerWidth, height,isLadder);
        if (player_y > screen_y)
        {
          player_x = 780;
          player_y = 672;
          velocityY = 0;
        }

        PlayerSprite.setPosition(player_x, player_y);
        window.draw(PlayerSprite);

        // Health pickup logic
        update_health_pickup(health_spawn_timer, health_pickup_active, health_x, health_y, health_pickup_sprite, cell_size, width);
    if(health_pickup_active && player_x < health_x+64 && player_x + PlayerWidth > health_x &&player_y < health_y + 64 &&player_y + PlayerHeight > health_y)
        {
               health+=100;
               health_pickup_active = false;
        }
             // Update health bar
        if (health > max_health) {
            health = max_health;
        }
        if (health < 0)
        {
            health = 0;
        }
        if(Keyboard::isKeyPressed(Keyboard::H))
        {
            health -= 1;
        }
    
    // Cut health bar_fill sprite
    int new_bar_width = (health * full_bar_width) / max_health;
    bar_fill_sprite.setTextureRect(IntRect(0, 0, new_bar_width, full_bar_height));

    // powerups
    
    
        // Draw health bar
        window.draw(bar_back_sprite);
        window.draw(bar_fill_sprite);

        if(health_pickup_active)
        {
            window.draw(health_pickup_sprite);
        }


        window.display();
    }

    // Stopping music and deleting level array
    lvlMusic.stop();
   

    return 0;
}

