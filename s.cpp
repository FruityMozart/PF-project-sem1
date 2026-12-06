#include <iostream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include "movement.h"
#include "monsters.h"
#include "level1.h"
#include "animation.h"
#include "weapon.h"

using namespace sf;
using namespace std;

int screen_x = 1152;
int screen_y = 896;

void display_level(RenderWindow& window, char lvl[][MAP_W],Sprite& bgSprite,Sprite& blockSprite,Sprite& bridgeSprite,Sprite& crackSprite,Sprite& crackedSprite,Sprite& hazardSprite,Sprite& ladderSprite,Sprite& trussSprite,Sprite& wallSprite,Sprite& truSprite, Sprite& trusSprite,const int height,const int screen_cols,const int cell_size,int currentScreen,float fragileTimers[][MAP_W])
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
            { float shakeX = (fragileTimers[i][j] > 0.0f) ? ((int)(fragileTimers[i][j] * 60) % 7 - 3) : 0;
float shakeY = (fragileTimers[i][j] > 0.0f) ? ((int)(fragileTimers[i][j] * 60) % 5 - 2) : 0;
              crackSprite.setPosition(px + shakeX, py + shakeY);
              window.draw(crackSprite);
              }
          else if (t == 'J')
            { float shakeX = (fragileTimers[i][j] > 0.0f) ? ((int)(fragileTimers[i][j] * 60) % 7 - 3) : 0;
float shakeY = (fragileTimers[i][j] > 0.0f) ? ((int)(fragileTimers[i][j] * 60) % 5 - 2) : 0;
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

void player_gravity(char lvl[][MAP_W], float& offset_y, float& velocityY, bool& onGround, const float& gravity, float& terminal_Velocity, float& player_x, float& player_y, const int cell_size, int& Pheight, int& Pwidth, const int height, bool isLadder)
{ if (isLadder) return;
  offset_y = player_y + velocityY;

  int left_col = (int)(player_x + 2) / cell_size;
  int mid_col = (int)(player_x + Pwidth / 2) / cell_size;
  int right_col = (int)(player_x + Pwidth - 2) / cell_size;

    // 1. Moving UPWARD Jumping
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
    // 2. Moving DOWNWARD Falling or Standing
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
      }
  }
  
void update_fragile_blocks(char lvl[][MAP_W], float fragileTimers[][MAP_W], float player_x, float player_y, int Pwidth, int Pheight, bool onGround, int cell_size, int height, int width, float dt)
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


// every enemy touched by a weapon dies
void kill_hit_enemies(int next_enemy, int enemies_type[], float enemies_x[], float enemies_y[], bool enemies_alive[], bool enemies_spawned[], bool enemies_on_ground[], bool facingLeft, float player_x, float player_y, int Pwidth, int Pheight, int whipTimer, float bulletX[], float bulletY[], bool bulletActive[], int maxBullets, float gX[], float gY[], int gFuse[], int gState[], int maxGrenades)
{ for (int i = 0; i < next_enemy; i++)
    { if (!enemies_spawned[i] || !enemies_alive[i])
        continue;

      // a fish under the water cannot be hit
      if (enemies_type[i] == 6 && enemies_on_ground[i])
        continue;

      int enemy_width, enemy_height;
      get_enemy_size(enemies_type[i], enemy_width, enemy_height);

      int damage = weapon_damage_to_enemy(enemies_x[i], enemies_y[i], enemy_width, enemy_height, facingLeft, player_x, player_y, Pwidth, Pheight, whipTimer, bulletX, bulletY, bulletActive, maxBullets, gX, gY, gFuse, gState, maxGrenades);

      if (damage > 0)
        enemies_alive[i] = 0;
    }
}

int main()
{ RenderWindow window(VideoMode(screen_x, screen_y), "VICE: Project Doom");
  Clock frameClock;

  const int cell_size = 64;
  const int height = 14;
  const int screen_cols = 18;
  const int total_screens = 14;
  const int width = screen_cols * total_screens;
  const int screen_width = screen_cols * cell_size;
  int currentScreen = 0;
  
  char lvl[MAP_H][MAP_W];
  float fragileTimers[MAP_H][MAP_W];
  clear_map(lvl, height, width);
  reset_fragile_timers(fragileTimers, height, width);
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

    // Tile Textures Sprites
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
    bool facingLeft = false;

    Texture whipTexture;
    Sprite whipSprite;
    whipTexture.loadFromFile("Data/player_whip.png");
    whipSprite.setTexture(whipTexture);

    const int maxBullets = 10;
    float bulletX[10], bulletY[10], bulletDir[10];
    bool bulletActive[10];

   const int maxGrenades = 3;
   float gX[3], gY[3], gVX[3], gVY[3];
   int gFuse[3], gState[3];

  reset_weapons(currentWeapon, bulletsLeft, grenadesLeft, cooldown, whipTimer, bulletActive, maxBullets, gState, maxGrenades);

   // First Screen Title Screen Wait for Enter
   Texture titleTex;
   titleTex.loadFromFile("Data/title.png");
   Sprite titleSprite(titleTex);
   titleSprite.setScale( (float)screen_x / titleTex.getSize().x,  (float)screen_y / titleTex.getSize().y);

    bool startGame = false;
    Event titleEvent;
    while (window.isOpen() && !startGame)
    { while (window.pollEvent(titleEvent))
        { if (titleEvent.type == Event::Closed)
             window.close();
          }
         if (Keyboard::isKeyPressed(Keyboard::Return))
            startGame = true;
         window.clear();
         window.draw(titleSprite);
         window.display();
       }

    // LEVEL 1
    bgSprite.setTexture(bgTex2);
    bgSprite.setTextureRect(IntRect(0, 0, bgTex2.getSize().x, bgTex2.getSize().y));
    bgSprite.setScale((float)screen_x / bgTex2.getSize().x, (float)screen_y / bgTex2.getSize().y);
    bgSprite.setPosition(0, 0);

    player_x = 20;
    player_y = 672;
    PlayerSprite.setPosition(player_x, player_y);
    
    // enemy declarations
    const int max_enemy = 40;
    int num_crawlers = 0;          // level 1 4 crawlers 5 jumpers 6 insects no leopards
    int num_jumpers = 0;
    int num_flying_insects = 3;
    int num_leopards = 3;
    int num_green_shooters = 3;    // level 2 10 leopards 4 green shooters 8 tribal warriors
    int num_tribal_warriors = 3;   // level 3 10 leaping fish 8 tribal warriors 10 leopards 7 insects 5 jumpers
    int num_leaping_fish = 3;

    int enemies_type[max_enemy];
    float enemies_x[max_enemy];
    float enemies_y[max_enemy];
    float enemies_speed[max_enemy];
    float enemies_jump_strength[max_enemy];
    float enemies_velocityY[max_enemy];
    float enemies_jump_range[max_enemy];
    float enemies_min_y[max_enemy];
    float enemies_max_y[max_enemy];

    bool enemies_alive[max_enemy];
    bool enemies_spawned[max_enemy];
    bool enemies_on_ground[max_enemy];
    int enemy_frame[max_enemy];
    int enemy_timer[max_enemy];
    bool enemies_attacking[max_enemy];

    // projectiles bolts fireballs every enemy has one slot with its own index
    int shoot_timer[max_enemy];
    float proj_x[max_enemy];
    float proj_y[max_enemy];
    float proj_speed[max_enemy];
    bool proj_active[max_enemy];
    Sprite proj_sprites[max_enemy];

    Sprite enemies_sprites[max_enemy];

    Texture crawler_texture[3];
    Texture jumper_texture[3];
    Texture insect_texture[3];
    Texture leopard_texture[3];
    Texture shooter_texture[3];
    Texture warrior_texture[3];
    Texture fish_texture[3];
    Texture bolt_texture;
    Texture fireball_texture;

    crawler_texture[0].loadFromFile("Data/viceprojectdoom_monster_sprites/spiked_crawler_frame_1.png");
    crawler_texture[1].loadFromFile("Data/viceprojectdoom_monster_sprites/spiked_crawler_frame_2.png");
    crawler_texture[2].loadFromFile("Data/viceprojectdoom_monster_sprites/spiked_crawler_frame_3.png");

    jumper_texture[0].loadFromFile("Data/viceprojectdoom_monster_sprites/blue_jumping_enemy_frame_1.png");
    jumper_texture[1].loadFromFile("Data/viceprojectdoom_monster_sprites/blue_jumping_enemy_frame_2.png");
    jumper_texture[2].loadFromFile("Data/viceprojectdoom_monster_sprites/blue_jumping_enemy_frame_3.png");

    insect_texture[0].loadFromFile("Data/viceprojectdoom_monster_sprites/fly_1.png");
    insect_texture[1].loadFromFile("Data/viceprojectdoom_monster_sprites/fly_2.png");
    insect_texture[2].loadFromFile("Data/viceprojectdoom_monster_sprites/fly_3.png");

    leopard_texture[0].loadFromFile("Data/viceprojectdoom_monster_sprites/leopard_frame_1.png");
    leopard_texture[1].loadFromFile("Data/viceprojectdoom_monster_sprites/leopard_frame_2.png");
    leopard_texture[2].loadFromFile("Data/viceprojectdoom_monster_sprites/leopard_frame_3.png");

    shooter_texture[0].loadFromFile("Data/viceprojectdoom_monster_sprites/green_shooter_frame_1.png");
    shooter_texture[1].loadFromFile("Data/viceprojectdoom_monster_sprites/green_shooter_frame_2.png");
    shooter_texture[2].loadFromFile("Data/viceprojectdoom_monster_sprites/green_shooter_frame_3.png");

    warrior_texture[0].loadFromFile("Data/viceprojectdoom_monster_sprites/tribal_warrior_frame_1.png");
    warrior_texture[1].loadFromFile("Data/viceprojectdoom_monster_sprites/tribal_warrior_frame_2.png");
    warrior_texture[2].loadFromFile("Data/viceprojectdoom_monster_sprites/tribal_warrior_frame_3.png");

    fish_texture[0].loadFromFile("Data/viceprojectdoom_monster_sprites/leaping_fish_frame_1.png");
    fish_texture[1].loadFromFile("Data/viceprojectdoom_monster_sprites/leaping_fish_frame_2.png");
    fish_texture[2].loadFromFile("Data/viceprojectdoom_monster_sprites/leaping_fish_frame_3.png");

    bolt_texture.loadFromFile("Data/viceprojectdoom_monster_sprites/green_shooter_bolt.png");
    fireball_texture.loadFromFile("Data/viceprojectdoom_monster_sprites/fish_fireball.png");

    bool enemies_initialized = 0;
    int randint = 0;
    int spawn_counter = 0;
    int next_enemy = 0;

    Text levelText;
    levelText.setFont(font);
    levelText.setString("LEVEL 1");
    levelText.setCharacterSize(160);
    levelText.setFillColor(Color(150,150,150));
    levelText.setPosition(250, 330);

    window.clear();
   display_level(window, lvl, bgSprite,blockSprite, bridgeSprite, crackSprite,crackedSprite, hazardSprite, ladderSprite,trussSprite, wallSprite,truSprite, trusSprite,height, screen_cols, cell_size, currentScreen, fragileTimers);
   window.draw(PlayerSprite);
   window.draw(levelText);
   window.display();
   wait_seconds(window, 3.0f);

    Event ev;

    // Main loop
    while (window.isOpen())
    { while (window.pollEvent(ev))
        { if (ev.type == Event::Closed) window.close();
          }
          if (Keyboard::isKeyPressed(Keyboard::Escape)) window.close();

           window.clear();
        
        
        // Player movement physics
        handle_up(lvl, player_x, player_y, velocityY, onGround, isLadder, jump_strength, climb_speed, cell_size, PlayerHeight, PlayerWidth, height);
        
        handle_down(lvl, player_x, player_y, velocityY, PlayerHeight, normal_height, duckHeight, PlayerWidth, cell_size, height, onGround, isLadder, climb_speed, PlayerSprite, PlayerTexture, PlayerDuckTexture);
        
        player_movement(lvl, player_x, player_y, player_speed, cell_size, PlayerHeight, PlayerWidth, width, height, PlayerSprite, player_scale, duckHeight);
        
        player_gravity(lvl, offset_y, velocityY, onGround, gravity, terminal_Velocity, player_x, player_y, cell_size, PlayerHeight, PlayerWidth, height, isLadder);
        
        update_fragile_blocks(lvl, fragileTimers, player_x, player_y, PlayerWidth, PlayerHeight, onGround, cell_size, height, width, 1.0f / 60.0f);
        
        update_player_animation(PlayerSprite, PlayerTexture, PlayerDuckTexture, walkTex, jumpTex, climbTex, crouchTex, onGround, isLadder, PlayerHeight, duckHeight, animFrame, animTimer);
        
        // facing follows the last direction key like the movement code
        if (Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A))
          facingLeft = true;
        if (Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D))
          facingLeft = false;
        switch_weapon(currentWeapon, qWasDown);
        fire_weapon(currentWeapon, facingLeft, player_x, player_y, PlayerWidth, PlayerHeight, bulletsLeft, grenadesLeft, cooldown, whipTimer, bulletX, bulletY, bulletDir, bulletActive, maxBullets, gX, gY, gVX, gVY, gFuse, gState, maxGrenades);
        update_weapons(lvl, height, width, cell_size, player_x, bulletX, bulletY, bulletDir, bulletActive, maxBullets, gX, gY, gVX, gVY, gFuse, gState, maxGrenades);

        // weapons kill any enemy they touch
        kill_hit_enemies(next_enemy, enemies_type, enemies_x, enemies_y, enemies_alive, enemies_spawned, enemies_on_ground, facingLeft, player_x, player_y, PlayerWidth, PlayerHeight, whipTimer, bulletX, bulletY, bulletActive, maxBullets, gX, gY, gFuse, gState, maxGrenades);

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
        manage_enemies(lvl, window, num_crawlers, num_jumpers, num_flying_insects, num_leopards, num_green_shooters, num_tribal_warriors, num_leaping_fish, enemies_type, enemies_x, enemies_y, enemies_speed, enemies_jump_strength, enemies_velocityY, enemies_alive, enemies_spawned, enemies_on_ground, enemies_jump_range, enemies_min_y, enemies_max_y, enemies_sprites, crawler_texture, jumper_texture, insect_texture, leopard_texture, shooter_texture, warrior_texture, fish_texture, bolt_texture, fireball_texture, enemy_frame, enemy_timer, enemies_attacking, shoot_timer, proj_x, proj_y, proj_speed, proj_active, proj_sprites, player_x, player_y, PlayerWidth, PlayerHeight, cell_size, width, height, gravity, terminal_Velocity, enemies_initialized, randint, spawn_counter, next_enemy, currentScreen, screen_width);
        // a flipped sprite is drawn to the left of its position so move it by its width
        float flip_shift = 0;
        if (facingLeft)
          flip_shift = (PlayerHeight == duckHeight) ? 16 * player_scale : 18 * player_scale;
        PlayerSprite.setPosition(player_x - currentScreen * screen_width + flip_shift, player_y);
        window.draw(PlayerSprite);
        draw_weapons(window, currentScreen * screen_width, facingLeft, player_x, player_y, PlayerWidth, PlayerHeight, 0, bulletX, bulletY, bulletActive, maxBullets, gX, gY, gFuse, gState, maxGrenades);

        // neon whip slash sprite is 100 wide like the whip hitbox
        if (whipTimer > 0)
        { float whip_y = player_y + PlayerHeight * 0.2f;
          if (facingLeft)
          { whipSprite.setScale(-1, 1);
            whipSprite.setPosition(player_x - currentScreen * screen_width, whip_y);
          }
          else
          { whipSprite.setScale(1, 1);
            whipSprite.setPosition(player_x + PlayerWidth - currentScreen * screen_width, whip_y);
          }
          window.draw(whipSprite);
        }

        draw_weapon_hud(window, font, currentWeapon, bulletsLeft, grenadesLeft);
        window.display();

        // keep the game at 60 frames per second
        while (frameClock.getElapsedTime().asSeconds() < 1.0f / 60.0f)
          { }
        frameClock.restart();
    }

    lvlMusic.stop();

    

    return 0;
}

