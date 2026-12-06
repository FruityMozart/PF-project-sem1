
#ifndef MONSTERS_H
#define MONSTERS_H

#include <SFML/Graphics.hpp>
using namespace sf;

// player gravity is defined in s.cpp
void player_gravity(char **lvl, float &offset_y, float &velocityY,bool &onGround, const float &gravity, float &terminal_Velocity, float &player_x, float &player_y, const int cell_size,int &Pheight, int &Pwidth, const int height, bool isLadder);


// basic movements

void moveleftright(char **lvl, float &x, float &y, float &speed,const int &cell_size, int hight)
{
    float offset_x = x + speed;

    if (offset_x >= 0)
    {
        int offset_col = (int)offset_x / cell_size;
        int top_row = (int)y / cell_size;
        int mid_row = (int)(y + hight / 2) / cell_size;
        int bottom_row = (int)(y + hight - 1) / cell_size;

        if (lvl[top_row][offset_col] != '#' &&
            lvl[mid_row][offset_col] != '#' &&
            lvl[bottom_row][offset_col] != '#')
        {
            x = offset_x;
        }
    }
}

void jump(float &velocityY, bool &onGround, float jump_strength)
{
    velocityY = -jump_strength;
    onGround = false;
}


void draw(Sprite &sprite, float &x, float &y)
{
    sprite.setPosition(x, y);
}


// enemy horizontal movement
// used by enemies that chase the player

void move_enemy_horizontal(char **lvl, float &x, float &y, float &speed, const int &cell_size, int &enemy_height, int &enemy_width, int width)
{
    float current_x;

    // moving right
    if (speed > 0)
    {
        current_x = x + enemy_width;

        // check level boundary
        // to be replaced when map made for diffrent screen per map
        if ((int)(current_x + speed) / cell_size >= width)
        {
            speed = -speed;
            return;
        }

        moveleftright(lvl, current_x, y, speed, cell_size, enemy_height);

        // if wall blocks movement, turn around
        if (current_x == x + enemy_width)
        {
            speed = -speed;
        }
        else
        {
            x = current_x - enemy_width;
        }
    }

    // moving left
    else if (speed < 0)
    {
        current_x = x;

        moveleftright(lvl, current_x, y, speed, cell_size, enemy_height);

        // if wall blocks movement, turn around
        if (current_x == x)
        {
            speed = -speed;
        }
        else
        {
            x = current_x;
        }
    }
}

void enemy_follow_player(char **lvl, float &x, float &y, float &speed, float player_x, const int cell_size, int enemy_height, int enemy_width, const int width)
{
    // face towards player
    if (speed < 0) speed = -speed;

    if (player_x < x + enemy_width / 2)
    {
        speed = -speed;
    }

    move_enemy_horizontal(lvl, x, y, speed, cell_size, enemy_height, enemy_width, width);
}

// enemy 1 crawler

void move_crawler(char **lvl, float &x, float &y, float &speed, const int &cell_size, int hight, int &enemy_height, int &enemy_width, int &width)
{
    float current_x = x;

    move_enemy_horizontal(lvl, x, y, speed, cell_size, enemy_height, enemy_width, width);

    // coordinates of bottom square
    int floor_row = (int)(y + hight + 1) / cell_size;
    int offset_col = (int)(current_x) / cell_size;

    // check if cannot move or there is no floor
    if (current_x == x || lvl[floor_row][offset_col] == '.')
    {
        speed = -speed;
    }
    else
    {
        x = current_x;
    }
}


// enemy 2 jumper

void move_jumper(char **lvl, float &x, float &y, float &speed,float &velocityY, bool &onGround, float &player_x,float &jump_strength, const float &gravity,float &terminal_Velocity, const int &cell_size,int &enemy_height, int &enemy_width,const int &width, const int &height)
{
    // decide direction towards player
    if (player_x > x)
    {
        if (speed < 0)
        {
            speed = -speed;
        }
    }
    else
    {
        if (speed > 0)
        {
            speed = -speed;
        }
    }

    // horizontal movement
    move_enemy_horizontal(lvl, x, y, speed, cell_size, enemy_height, enemy_width, width);

    // jump whenever the enemy lands
    if (onGround)
    {
        jump(velocityY, onGround, jump_strength);
    }

    // use existing player gravity function
    float offset_y = y;

    int jumper_height = enemy_height;
    int jumper_width = enemy_width;

    player_gravity(lvl, offset_y, velocityY, onGround,gravity, terminal_Velocity, x, y,cell_size, jumper_height, jumper_width,height, false);
}


// enemy 4 flying insect
void move_flying_insect(char **lvl, float &x, float &y, float &speed, float &vertical_speed, float &min_y, float max_y, const int &cell_size, int &enemy_height, int &enemy_width, int &width)
{
    // horizontal movement
    move_enemy_horizontal(lvl, x, y, speed, cell_size, enemy_height, enemy_width, width);

    // vertical hovering
    y += vertical_speed;

    if (y <= min_y || y >= max_y)
    {
        vertical_speed = -vertical_speed;
    }
}


// enemy 5 leopard
void move_leopard(char **lvl, float &x, float &y, float &speed, float &velocityY, bool &onGround, float player_x, float jump_strength, const float &gravity, float &terminal_Velocity, const int cell_size, int enemy_height, int enemy_width, const int width, const int height, float jump_range)
{
    // move towards player
    enemy_follow_player(lvl, x, y, speed, player_x, cell_size, enemy_height, enemy_width, width);

    // jump when player is close
    if (onGround && (player_x - (x + enemy_width / 2) <= jump_range) && (player_x - (x + enemy_width / 2) >= -jump_range))
    {
        jump(velocityY, onGround, jump_strength);
    }

    // apply gravity
    player_gravity(lvl, y, velocityY, onGround,gravity, terminal_Velocity, x, y,cell_size, enemy_height, enemy_width,height, false);
}



#endif
