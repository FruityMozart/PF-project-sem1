#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include "movement.h"
#include "level1.h"
<<<<<<< HEAD
#include "animation.h"
#include "weapon.h"
=======
#include "powerups.h"
>>>>>>> 8e9af9d2941405b75e0c42b0d543c4469771e20f

using namespace sf;
using namespace std;

int screen_x = 1152;
int screen_y = 896;

void display_level(RenderWindow& window, char** lvl,Sprite& bgSprite,Sprite& blockSprite,Sprite& bridgeSprite,Sprite& crackSprite,Sprite& crackedSprite,Sprite& hazardSprite,Sprite& ladderSprite,Sprite& trussSprite,Sprite& wallSprite,Sprite& truSprite, Sprite& trusSprite,const int height,const int screen_cols,const int cell_size,int currentScreen,float** fragileTimers)
{  window.draw(bgSprite);
   int firstCol = currentScreen * screen_cols;

    for (int i = 0; i < height; i++)
    { for (int j = firstCol; j < firstCol + screen_cols; j++)
        { float px = (j - firstCol) * cell_size;
          float py = i * cell_size;
          char t = lvl[i][j];

          if (t == 'B')
            { blockSprite.setPosition(px, py);
              window.draw(blockSprite);
              }
          else if (t == 'P')
            { bridgeSprite.setPosition(px, py);
              window.draw(bridgeSprite);
              }
          else if (t == 'C')
            { float shakeX = (fragileTimers[i][j] > 0.0f) ? (rand() % 7 - 3) : 0;
              float shakeY = (fragileTimers[i][j] > 0.0f) ? (rand() % 5 - 2) : 0;
              crackSprite.setPosition(px + shakeX, py + shakeY);
              window.draw(crackSprite);
              }
          else if (t == 'J')
            { float shakeX = (fragileTimers[i][j] > 0.0f) ? (rand() % 7 - 3) : 0;
              float shakeY = (fragileTimers[i][j] > 0.0f) ? (rand() % 5 - 2) : 0;
              crackedSprite.setPosition(px + shakeX, py + shakeY);
              window.draw(crackedSprite);
              }

          else if (t == 'H')
            { hazardSprite.setPosition(px, py);
              window.draw(hazardSprite);
              }
          else if (t == 'L')
            { ladderSprite.setPosition(px, py);
              window.draw(ladderSprite);
              }
          else if (t == 'T')
            { trussSprite.setPosition(px, py);
              window.draw(trussSprite);
              }
          else if (t == '#')
            { wallSprite.setPosition(px, py);
              window.draw(wallSprite);
              }
          else if (t == 'I')
            { truSprite.setPosition(px, py);
              window.draw(truSprite);
              }
          else if (t == 'E')
            { trusSprite.setPosition(px, py);
              window.draw(trusSprite);
              }
         }
      }
  }

void player_gravity(char** lvl, float& offset_y, float& velocityY, bool& onGround, const float& gravity, float& terminal_Velocity, float& player_x, float& player_y, const int cell_size, int& Pheight, int& Pwidth, const int height, bool isLadder)
{ if (isLadder) return;
  offset_y = player_y + velocityY;

  int left_col = (int)(player_x + 2) / cell_size;
  int mid_col = (int)(player_x + Pwidth / 2) / cell_size;
  int right_col = (int)(player_x + Pwidth - 2) / cell_size;

    // 1. Moving UPWARD (Jumping)
    if (velocityY < 0)
    { onGround = false;
      if (offset_y <= 0)
        { player_y = 0;
          velocityY = 0;
          return;
          }

    int top_row = (int)offset_y / cell_size;
    if (isSolid(lvl[top_row][left_col]) || isSolid(lvl[top_row][mid_col]) || isSolid(lvl[top_row][right_col]))
      { player_y = (top_row + 1) * cell_size;
        velocityY = 0;
        }
     else
      { player_y = offset_y;
        }
     }
    // 2. Moving DOWNWARD (Falling or Standing)
    else
    { int bottom_row = (int)(offset_y + Pheight) / cell_size;
      if (bottom_row < height && (isSolid(lvl[bottom_row][left_col]) || isSolid(lvl[bottom_row][mid_col]) || isSolid(lvl[bottom_row][right_col])))
        { onGround = true;
          velocityY = 0;
          player_y = (bottom_row * cell_size) - Pheight;
          }
      else
        { player_y = offset_y;
          onGround = false;
          }
     }

    if (!onGround)
    { velocityY += gravity;
      if (velocityY >= terminal_Velocity) velocityY = terminal_Velocity;
      }
  }


void wait_seconds(RenderWindow& window, float secs)
{ Clock clk;
  Event e;
  while (clk.getElapsedTime().asSeconds() < secs && window.isOpen())
    { while (window.pollEvent(e))
        { if (e.type == Event::Closed) window.close();
          }
      sf::sleep(sf::milliseconds(10));
      }
  }
  
void update_fragile_blocks(char** lvl, float** fragileTimers, float player_x, float player_y, int Pwidth, int Pheight, bool onGround, int cell_size, int height, int width, float dt)
{ if (onGround)
    { int foot_row = (int)(player_y + Pheight + 2) / cell_size;
      int left_col = (int)(player_x + 4) / cell_size;
      int right_col = (int)(player_x + Pwidth - 4) / cell_size;

      if (foot_row >= 0 && foot_row < height)
        { for (int col = left_col; col <= right_col; col++)
            { if (col >= 0 && col < width && (lvl[foot_row][col] == 'C' || lvl[foot_row][col] == 'J'))
                { if (fragileTimers[foot_row][col] == 0.0f)
                   fragileTimers[foot_row][col] = 0.01f;
                   }
                }
            }
        }

    for (int i = 0; i < height; i++)
    { for (int j = 0; j < width; j++)
        { if (fragileTimers[i][j] > 0.0f)
            { fragileTimers[i][j] += dt;
              if (fragileTimers[i][j] >= 1.0f && lvl[i][j] == 'C')
                { lvl[i][j] = 'J';
                  }
              if (fragileTimers[i][j] >= 2.0f)
                { lvl[i][j] = ' ';
                  fragileTimers[i][j] = 0.0f;
                  }
              }
          }
      }
  }


int main()
<<<<<<< HEAD
{ RenderWindow window(VideoMode(screen_x, screen_y), "VICE: Project Doom", Style::Resize);
  window.setVerticalSyncEnabled(true);
  window.setFramerateLimit(60);
=======
{
    RenderWindow window(VideoMode(screen_x, screen_y), "VICE: Project Doom", Style::Close);
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);
>>>>>>> 8e9af9d2941405b75e0c42b0d543c4469771e20f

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
  float** fragileTimers = allocate_fragile_timers(height, width);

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
  wallTexture.loadFromFile("Assets/Sprites/wall.png");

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
    float player_y = 672;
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
    Texture walkTex[4], climbTex[4], crouchTex[4], jumpTex;
    int animFrame = 0;
    int animTimer = 0;
    load_player_animations(walkTex, jumpTex, climbTex, crouchTex);

    // weapons
    int currentWeapon = 0;
    int bulletsLeft = 10;
    int grenadesLeft = 3;
    int cooldown = 0;
    int whipTimer = 0;
    bool qWasDown = false;

    const int maxBullets = 10;
    float bulletX[10], bulletY[10], bulletDir[10];
    bool bulletActive[10];

<<<<<<< HEAD
   const int maxGrenades = 3;
   float gX[3], gY[3], gVX[3], gVY[3];
   int gFuse[3], gState[3];

  reset_weapons(currentWeapon, bulletsLeft, grenadesLeft, cooldown, whipTimer, bulletActive, maxBullets, gState, maxGrenades);

   // First Screen (Title Screen - Wait for Enter)
   Texture titleTex;
   titleTex.loadFromFile("Data/title.png");
   Sprite titleSprite(titleTex);
   titleSprite.setScale( (float)screen_x / titleTex.getSize().x,  (float)screen_y / titleTex.getSize().y);

    window.setView(window.getDefaultView());
    bool startGame = false;
    Event titleEvent;
    while (window.isOpen() && !startGame)
    { while (window.pollEvent(titleEvent))
        { if (titleEvent.type == Event::Closed)
             window.close();
           if (titleEvent.type == Event::KeyPressed && titleEvent.key.code == Keyboard::Return)
              startGame = true;
          }
         window.clear();
         window.draw(titleSprite);
         window.display();
       }

    // LEVEL 1
    bgSprite.setTexture(bgTex2, true);
    bgSprite.setScale((float)screen_x / bgTex2.getSize().x, (float)screen_y / bgTex2.getSize().y);
    bgSprite.setPosition(0, 0);

    player_x = 20;
    player_y = 672;
    PlayerSprite.setPosition(player_x, player_y);

    Text levelText;
    levelText.setFont(font);
    levelText.setString("LEVEL 1");
    levelText.setCharacterSize(160);
    levelText.setFillColor(Color(150,150,150));
    levelText.setOutlineColor(Color(80,80,80));
    levelText.setOutlineThickness(8);
    levelText.setStyle(Text::Bold | Text::Italic);
    FloatRect tb = levelText.getLocalBounds();
    levelText.setOrigin(tb.left + tb.width / 2.0f, tb.top + tb.height / 2.0f);
    levelText.setPosition(screen_x / 2.0f, screen_y / 2.0f);

    window.clear();
   display_level(window, lvl, bgSprite,blockSprite, bridgeSprite, crackSprite,crackedSprite, hazardSprite, ladderSprite,trussSprite, wallSprite,truSprite, trusSprite,height, screen_cols, cell_size, currentScreen, fragileTimers);
   window.draw(PlayerSprite);
   window.draw(levelText);
   window.display();
   wait_seconds(window, 3.0f);
=======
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
>>>>>>> 8e9af9d2941405b75e0c42b0d543c4469771e20f


    // Main loop
    while (window.isOpen())
    { while (window.pollEvent(ev))
        { if (ev.type == Event::Closed) window.close();
          }
          if (Keyboard::isKeyPressed(Keyboard::Escape)) window.close();

           window.clear();
        
        
        // Player movement & physics
        handle_up(lvl, player_x, player_y, velocityY, onGround, isLadder, jump_strength, climb_speed, cell_size, PlayerHeight, PlayerWidth, height);
        
        handle_down(lvl, player_x, player_y, velocityY, PlayerHeight, normal_height, duckHeight, PlayerWidth, cell_size, height, onGround, isLadder, climb_speed, PlayerSprite, PlayerTexture, PlayerDuckTexture);
        
        player_movement(lvl, player_x, player_y, player_speed, cell_size, PlayerHeight, PlayerWidth, width, height, PlayerSprite, player_scale, duckHeight);
        
        player_gravity(lvl, offset_y, velocityY, onGround, gravity, terminal_Velocity, player_x, player_y, cell_size, PlayerHeight, PlayerWidth, height, isLadder);
        
        update_fragile_blocks(lvl, fragileTimers, player_x, player_y, PlayerWidth, PlayerHeight, onGround, cell_size, height, width, 1.0f / 60.0f);
        
        update_player_animation(PlayerSprite, PlayerTexture, PlayerDuckTexture, walkTex, jumpTex, climbTex, crouchTex, onGround, isLadder, PlayerHeight, duckHeight, animFrame, animTimer);
        
        bool facingLeft = (PlayerSprite.getScale().x < 0);
        switch_weapon(currentWeapon, qWasDown);
        fire_weapon(currentWeapon, facingLeft, player_x, player_y, PlayerWidth, PlayerHeight, bulletsLeft, grenadesLeft, cooldown, whipTimer, bulletX, bulletY, bulletDir, bulletActive, maxBullets, gX, gY, gVX, gVY, gFuse, gState, maxGrenades);
        update_weapons(lvl, height, width, cell_size, player_x, bulletX, bulletY, bulletDir, bulletActive, maxBullets, gX, gY, gVX, gVY, gFuse, gState, maxGrenades);
        currentScreen = (int)player_x / screen_width;

if (currentScreen >= total_screens)
    currentScreen = total_screens - 1;

if (currentScreen < 0)
    currentScreen = 0;

        // Respawn if player falls off screen
        if (player_y > screen_y)
        {   player_x = 20;
            player_y = 672;
            velocityY = 0;
            isLadder = false;
            }


        window.clear();
        display_level(window, lvl, bgSprite,blockSprite, bridgeSprite, crackSprite,crackedSprite, hazardSprite, ladderSprite,trussSprite, wallSprite,truSprite, trusSprite,height, screen_cols, cell_size, currentScreen, fragileTimers);
        PlayerSprite.setPosition(player_x - currentScreen * screen_width,player_y);
        window.draw(PlayerSprite);
<<<<<<< HEAD
        draw_weapons(window, currentScreen * screen_width, facingLeft, player_x, player_y, PlayerWidth, PlayerHeight, whipTimer, bulletX, bulletY, bulletActive, maxBullets, gX, gY, gFuse, gState, maxGrenades);
        draw_weapon_hud(window, font, currentWeapon, bulletsLeft, grenadesLeft);
=======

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


>>>>>>> 8e9af9d2941405b75e0c42b0d543c4469771e20f
        window.display();
    }

    lvlMusic.stop();

    for (int i = 0; i < height; i++)
        delete[] lvl[i];
    delete[] lvl;
        free_fragile_timers(fragileTimers, height);

    return 0;
}

