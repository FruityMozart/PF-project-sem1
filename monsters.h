
#ifndef MONSTERS_H
#define MONSTERS_H

#include <SFML/Graphics.hpp>
#include <ctime>
#include "movement.h"
using namespace sf;

// player gravity is defined in s.cpp
void player_gravity(char lvl[][MAP_W], float &offset_y, float &velocityY,bool &onGround, const float &gravity, float &terminal_Velocity, float &player_x, float &player_y, const int cell_size,int &Pheight, int &Pwidth, const int height, bool isLadder);

// knock off rand
// uses long long so the multiplication cannot overflow
// and returns the HIGH bits because the low bits of this kind of generator are not random
int my_rand(int &randint)
{
    long long temp = randint;
    temp = (temp * 1103515245LL + 12345) % 2147483648LL;
    randint = (int)temp;
    return randint / 65536;
}
// basic movements

void moveleftright(char lvl[][MAP_W], float &x, float &y, float &speed,const int &cell_size, int hight)
{
    float offset_x = x + speed;

    if (offset_x >= 0)
    {
        int offset_col = (int)offset_x / cell_size;
        int top_row = (int)y / cell_size;
        int mid_row = (int)(y + hight / 2) / cell_size;
        int bottom_row = (int)(y + hight - 1) / cell_size;

        if (!isSolid(lvl[top_row][offset_col]) &&
            !isSolid(lvl[mid_row][offset_col]) &&
            !isSolid(lvl[bottom_row][offset_col]))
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


// enemy horizontal movement
void move_enemy_horizontal(char lvl[][MAP_W], float &x, float &y, float &speed, const int &cell_size, int &enemy_height, int &enemy_width, int width)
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

        // if wall blocks movement turn around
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

        // if wall blocks movement turn around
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

void enemy_follow_player(char lvl[][MAP_W], float &x, float &y, float &speed, float player_x, const int cell_size, int enemy_height, int enemy_width, const int width)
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

void move_crawler(char lvl[][MAP_W], float &x, float &y, float &speed, const int &cell_size, int &enemy_height, int &enemy_width, int &width, int height)
{
    float next_x = x + speed;

    int floor_row = (int)(y + enemy_height) / cell_size;
    int first_col = (int)(next_x + 1) / cell_size;
    int last_col = (int)(next_x + enemy_width - 1) / cell_size;

    if(floor_row < 0 || floor_row >= height)
    {
        speed = -speed;
        return;
    }

    for(int i = first_col; i <= last_col; i++)
    {
        if(i < 0 || i >= width || !isSolid(lvl[floor_row][i]))
        {
            speed = -speed;
            return;
        }
    }

    move_enemy_horizontal(lvl, x, y, speed, cell_size, enemy_height, enemy_width, width);
}

// enemy 2 jumper

void move_jumper(char lvl[][MAP_W], float &x, float &y, float &speed,float &velocityY, bool &onGround, float &player_x,float &jump_strength, const float &gravity,float &terminal_Velocity, const int &cell_size,int &enemy_height, int &enemy_width,const int &width, const int &height)
{
    // horizontal movement
    enemy_follow_player(lvl, x, y, speed, player_x, cell_size, enemy_height, enemy_width, width);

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


// enemy 3 flying insect
void move_flying_insect(char lvl[][MAP_W], float &x, float &y, float &speed, float &vertical_speed, float &min_y, float max_y, const int &cell_size, int &enemy_height, int &enemy_width, int &width, int height)
{
    // horizontal movement
    move_enemy_horizontal(lvl, x, y, speed, cell_size, enemy_height, enemy_width, width);

    // vertical hovering
    float next_y = y + vertical_speed;

    if(next_y < min_y || next_y > max_y)
    {
        vertical_speed = -vertical_speed;
        next_y = y + vertical_speed;
    }

    int left_col = (int)x / cell_size;
    int right_col = (int)(x + enemy_width - 1) / cell_size;
    int top_row = (int)next_y / cell_size;
    int bottom_row = (int)(next_y + enemy_height - 1) / cell_size;

    bool blocked = false;

    for(int i = top_row; i <= bottom_row; i++)
    {
        for(int j = left_col; j <= right_col; j++)
        {
            if(i < 0 || i >= height || j < 0 || j >= width || isSolid(lvl[i][j]))
            {
                blocked = true;
            }
        }
    }

    if(blocked)
    {
        vertical_speed = -vertical_speed;
    }
    else
    {
        y = next_y;
    }
}


// enemy 4 leopard
void move_leopard(char lvl[][MAP_W], float &x, float &y, float &speed, float &velocityY, bool &onGround, float player_x, float jump_strength, const float &gravity, float &terminal_Velocity, const int cell_size, int enemy_height, int enemy_width, const int width, const int height, float jump_range)
{
    // move towards player
    enemy_follow_player(lvl, x, y, speed, player_x, cell_size, enemy_height, enemy_width, width);

    // jump when player is close
    if (onGround && (player_x - (x + enemy_width / 2) <= jump_range) && (player_x - (x + enemy_width / 2) >= -jump_range))
    {
        jump(velocityY, onGround, jump_strength);
    }

    // apply gravity offset y is a separate copy so it does not alias y
    float offset_y = y;
    player_gravity(lvl, offset_y, velocityY, onGround,gravity, terminal_Velocity, x, y,cell_size, enemy_height, enemy_width,height, false);
}


// enemy 5 green shooter
// it stands on its platform gravity only the shooting is done in manage enemies
void move_shooter(char lvl[][MAP_W], float &x, float &y, float &velocityY, bool &onGround, const float &gravity, float &terminal_Velocity, const int cell_size, int &enemy_height, int &enemy_width, const int height)
{
    float offset_y = y;

    player_gravity(lvl, offset_y, velocityY, onGround, gravity, terminal_Velocity, x, y, cell_size, enemy_height, enemy_width, height, false);
}

// enemy 6 tribal warrior
// true if the player is close enough and on about the same height for the warrior to chase
bool warrior_chasing(float x, float y, int enemy_width, float player_x, float player_y)
{
    float dx = player_x - (x + enemy_width / 2);
    float dy = player_y - y;

    return (dx <= 512 && dx >= -512 && dy < 128 && dy > -128);
}

// patrols its platform walks towards the player when the player is close
void move_warrior(char lvl[][MAP_W], float &x, float &y, float &speed, float &velocityY, bool &onGround, float player_x, float player_y, const float &gravity, float &terminal_Velocity, const int cell_size, int &enemy_height, int &enemy_width, int &width, const int height)
{
    if(warrior_chasing(x, y, enemy_width, player_x, player_y))
    {
        // face the player
        if(speed < 0) speed = -speed;

        if(player_x < x + enemy_width / 2)
        {
            speed = -speed;
        }
    }

    // move crawler already turns around at walls and platform edges
    move_crawler(lvl, x, y, speed, cell_size, enemy_height, enemy_width, width, height);

    float offset_y = y;

    player_gravity(lvl, offset_y, velocityY, onGround, gravity, terminal_Velocity, x, y, cell_size, enemy_height, enemy_width, height, false);
}

// enemy 7 leaping fish
// onGround true means the fish is in the water hidden at water y the jump function makes it leap out.
// wait timer counts the frames it stays under water. Returns true on the frame it reaches the top of its jump.
bool move_fish(float &x, float &y, float &velocityY, bool &onGround, int &wait_timer, float water_y, float jump_strength, const float &gravity, int enemy_width, float player_x, float jump_range)
{
    bool at_peak = false;

    if(onGround)
    {
        y = water_y;

        if(wait_timer < 90)
        {
            wait_timer++;
        }

        // leap when the player is close
        float dx = player_x - (x + enemy_width / 2);

        if(wait_timer >= 90 && dx <= jump_range && dx >= -jump_range)
        {
            jump(velocityY, onGround, jump_strength);
            wait_timer = 0;
        }
    }
    else
    {
        float old_velocityY = velocityY;

        y = y + velocityY;
        velocityY = velocityY + gravity;

        if(old_velocityY < 0 && velocityY >= 0)
        {
            at_peak = true;
        }

        // back in the water
        if(y >= water_y && velocityY > 0)
        {
            y = water_y;
            velocityY = 0;
            onGround = true;
        }
    }

    return at_peak;
}

void initialize_enemies(int num_crawlers, int num_jumpers, int num_flying_insects, int num_leopards, int num_green_shooters, int num_tribal_warriors, int num_leaping_fish, int enemies_type[], float enemies_x[], float enemies_y[], float enemies_speed[], float enemies_jump_strength[], float enemies_velocityY[], bool enemies_alive[], bool enemies_spawned[], bool enemies_on_ground[], float enemies_jump_range[], float enemies_min_y[], float enemies_max_y[], int &randint)
{
    int enemy;
    int num_enemies = num_crawlers + num_jumpers + num_flying_insects + num_leopards + num_green_shooters + num_tribal_warriors + num_leaping_fish;

    for(int i = 0; i < num_enemies; ++i)
    {
        enemies_spawned[i] = 0;
        enemies_alive[i] = 0;
        enemies_on_ground[i] = 1;
        enemies_jump_strength[i] = 0;
        enemies_jump_range[i] = 0;
        enemies_velocityY[i] = 0;
        enemies_x[i] = 0;
        enemies_y[i] = 0;
        enemies_min_y[i] = 0;
        enemies_max_y[i] = 0;
        enemies_speed[i] = 0;

        // pick a random type. if none of that type are left pick again for the same slot
        // 0 crawler 1 jumper 2 insect 3 leopard 4 green shooter 5 tribal warrior 6 leaping fish
        enemy = my_rand(randint) % 7;

        switch(enemy)
        {
            case 0:
                if(num_crawlers > 0)
                {
                    num_crawlers--;
                    enemies_type[i] = 0;
                    enemies_speed[i] = 2.5f;
                }
                else
                {
                    i--;
                }
                break;

            case 1:
                if(num_jumpers > 0)
                {
                    num_jumpers--;
                    enemies_type[i] = 1;
                    enemies_speed[i] = 3.5f;
                    enemies_jump_strength[i] = 16.0f;
                }
                else
                {
                    i--;
                }
                break;

            case 2:
                if(num_flying_insects > 0)
                {
                    num_flying_insects--;
                    enemies_type[i] = 2;
                    enemies_speed[i] = 3.0f;
                    enemies_on_ground[i] = 0;
                    enemies_velocityY[i] = 1.5f;
                }
                else
                {
                    i--;
                }
                break;

            case 3:
                if(num_leopards > 0)
                {
                    num_leopards--;
                    enemies_type[i] = 3;
                    enemies_speed[i] = 4.5f;
                    enemies_jump_strength[i] = 18.0f;
                    enemies_jump_range[i] = 160.0f;
                }
                else
                {
                    i--;
                }
                break;

            case 4:
                if(num_green_shooters > 0)
                {
                    num_green_shooters--;
                    enemies_type[i] = 4;
                }
                else
                {
                    i--;
                }
                break;

            case 5:
                if(num_tribal_warriors > 0)
                {
                    num_tribal_warriors--;
                    enemies_type[i] = 5;
                    enemies_speed[i] = 2.0f;
                }
                else
                {
                    i--;
                }
                break;

            case 6:
                if(num_leaping_fish > 0)
                {
                    num_leaping_fish--;
                    enemies_type[i] = 6;
                    enemies_jump_strength[i] = 22.0f;
                    enemies_jump_range[i] = 500.0f;
                }
                else
                {
                    i--;
                }
                break;
        }
    }
}

// hitbox is the size of the png times 2 so it always matches the sprite
void get_enemy_size(int type, int &enemy_width, int &enemy_height)
{
    // png sizes of crawler jumper insect leopard shooter warrior fish
    int widths[7] = {30, 20, 22, 30, 18, 22, 26};
    int heights[7] = {18, 22, 24, 18, 30, 32, 20};

    enemy_width = widths[type] * 2;
    enemy_height = heights[type] * 2;
}

// how far around its body an enemy can reach the player
// shooters and fish use it as their shooting range instead
int get_attack_range(int type)
{
    // crawler jumper insect leopard shooter warrior fish
    int ranges[7] = {10, 10, 10, 40, 500, 15, 450};

    return ranges[type];
}

// true if the player touches the enemy body grown by range pixels
bool in_attack_range(float ex, float ey, int ew, int eh, float px, float py, int pw, int ph, int range)
{
    return (ex - range < px + pw && ex + ew + range > px && ey - range < py + ph && ey + eh + range > py);
}

// for shooting enemies the player is within range pixels sideways and level with the enemy
bool in_line_of_fire(float ex, float ey, int ew, int eh, float px, float py, int pw, int ph, int range)
{
    return (ex - range < px + pw && ex + ew + range > px && ey < py + ph && ey + eh > py);
}

// put the right animation frame on the sprite
void set_enemy_texture(Sprite &sprite, int type, int frame, Texture crawler_texture[], Texture jumper_texture[], Texture insect_texture[], Texture leopard_texture[], Texture shooter_texture[], Texture warrior_texture[], Texture fish_texture[])
{
    switch(type)
    {
        case 0:
            sprite.setTexture(crawler_texture[frame]);
            break;

        case 1:
            sprite.setTexture(jumper_texture[frame]);
            break;

        case 2:
            sprite.setTexture(insect_texture[frame]);
            break;

        case 3:
            sprite.setTexture(leopard_texture[frame]);
            break;

        case 4:
            sprite.setTexture(shooter_texture[frame]);
            break;

        case 5:
            sprite.setTexture(warrior_texture[frame]);
            break;

        case 6:
            sprite.setTexture(fish_texture[frame]);
            break;
    }
}

// the pngs face right. true if the enemy should be drawn flipped to the left
bool enemy_facing_left(int type, float x, float y, int enemy_width, float speed, float player_x, float player_y)
{
    // jumper leopard shooter and fish always look at the player
    if(type == 1 || type == 3 || type == 4 || type == 6)
    {
        return (player_x < x + enemy_width / 2);
    }

    // the warrior looks at the player while chasing otherwise the way it walks
    if(type == 5 && warrior_chasing(x, y, enemy_width, player_x, player_y))
    {
        return (player_x < x + enemy_width / 2);
    }

    return (speed < 0);
}

// projectiles green shooter bolts type 4 and fish fireballs type 6
// every shooting enemy owns one projectile slot the one with the same index as the enemy
void get_projectile_size(int type, int &pw, int &ph)
{
    if(type == 4)
    {
        pw = 12 * 2;        // bolt png is 12 x 4
        ph = 4 * 2;
    }
    else
    {
        pw = 8 * 2;         // fireball png is 8 x 8
        ph = 8 * 2;
    }
}

float get_projectile_speed(int type)
{
    if(type == 4)
    {
        return 7.0f;
    }

    return 6.0f;
}

// shoot from the enemy towards the side the player is on
void fire_projectile(float &proj_x, float &proj_y, float &proj_speed, bool &proj_active, int type, float ex, float ey, int ew, int eh, float player_x)
{
    int pw, ph;
    get_projectile_size(type, pw, ph);

    if(player_x < ex + ew / 2)
    {
        proj_x = ex - pw;
        proj_speed = -get_projectile_speed(type);
    }
    else
    {
        proj_x = ex + ew;
        proj_speed = get_projectile_speed(type);
    }

    if(type == 4)
    {
        proj_y = ey + eh - ph - 8;      // low bolt the player has to jump over it
    }
    else
    {
        proj_y = ey + eh / 2 - ph / 2;
    }

    proj_active = true;
}

// moves the projectile sideways it disappears on a wall or when it leaves the screen
void move_projectile(char lvl[][MAP_W], float &proj_x, float proj_y, float proj_speed, bool &proj_active, int type, const int cell_size, const int width, const int height, float screen_left, int screen_width)
{
    int pw, ph;
    get_projectile_size(type, pw, ph);

    float next_x = proj_x + proj_speed;

    if(next_x < 0 || next_x + pw >= width * cell_size || next_x + pw < screen_left || next_x > screen_left + screen_width)
    {
        proj_active = false;
        return;
    }

    int col;

    if(proj_speed > 0)
    {
        col = (int)(next_x + pw) / cell_size;
    }
    else
    {
        col = (int)next_x / cell_size;
    }

    int top_row = (int)proj_y / cell_size;
    int bottom_row = (int)(proj_y + ph - 1) / cell_size;

    if(top_row < 0) top_row = 0;
    if(bottom_row >= height) bottom_row = height - 1;

    if(isSolid(lvl[top_row][col]) || isSolid(lvl[bottom_row][col]))
    {
        proj_active = false;
    }
    else
    {
        proj_x = next_x;
    }
}

bool enemy_spawn_valid(char lvl[][MAP_W], float x, float y, int enemy_width, int enemy_height, int type, const int cell_size, int width, int height, float player_x, float player_y, int player_width, int player_height, int next_enemy, int enemies_type[], float enemies_x[], float enemies_y[], bool enemies_spawned[], bool enemies_alive[])
{
    if(x < 0 || y < 0 || x + enemy_width > width * cell_size || y + enemy_height > height * cell_size)
    {
        return false;
    }

    int left_col = (int)x / cell_size;
    int right_col = (int)(x + enemy_width - 1) / cell_size;
    int top_row = (int)y / cell_size;
    int bottom_row = (int)(y + enemy_height - 1) / cell_size;

    for(int i = top_row; i <= bottom_row; i++)
    {
        for(int j = left_col; j <= right_col; j++)
        {
            if(isSolid(lvl[i][j]))
            {
                return false;
            }
        }
    }

    // ground enemies need a platform underneath insects fly fish live in the water
    if(type != 2 && type != 6)
    {
        int floor_row = (int)(y + enemy_height) / cell_size;

        if(floor_row >= height || !isSolid(lvl[floor_row][left_col]) || !isSolid(lvl[floor_row][right_col]))
        {
            return false;
        }
    }

    // dont spawn on the player
    if(x < player_x + player_width && x + enemy_width > player_x && y < player_y + player_height && y + enemy_height > player_y)
    {
        return false;
    }

    // dont spawn on another living enemy
    for(int i = 0; i < next_enemy; i++)
    {
        if(enemies_spawned[i] && enemies_alive[i])
        {
            int other_width, other_height;
            get_enemy_size(enemies_type[i], other_width, other_height);

            if(x < enemies_x[i] + other_width && x + enemy_width > enemies_x[i] && y < enemies_y[i] + other_height && y + enemy_height > enemies_y[i])
            {
                return false;
            }
        }
    }

    return true;
}

// y position for an enemy that is placed in row
float get_spawn_y(int type, int row, const int cell_size, int enemy_height, int height)
{
    if(type == 2)
    {
        return row * cell_size + (cell_size - enemy_height) / 2.0f;     // insects hover in the middle of the cell
    }

    if(type == 6)
    {
        return height * cell_size - enemy_height;                       // fish wait in the water at the bottom of the level
    }

    return row * cell_size - enemy_height;                              // everyone else stands on top of the row
}

bool find_enemy_spawn(char lvl[][MAP_W], int type, float &spawn_x, float &spawn_y, int enemy_width, int enemy_height, const int cell_size, int width, int height, float player_x, float player_y, int player_width, int player_height, int next_enemy, int enemies_type[], float enemies_x[], float enemies_y[], bool enemies_spawned[], bool enemies_alive[], int &randint, int first_col, int screen_cols)
{
    if(width <= 0 || height < 3 || screen_cols <= 0)
    {
        return false;
    }

    // try random positions first
    for(int i = 0; i < screen_cols * height; i++)
    {
        int col = first_col + my_rand(randint) % screen_cols;
        int row;

        if(type == 2)
        {
            row = 1 + my_rand(randint) % (height - 2);
        }
        else if(type == 6)
        {
            row = height - 1;
        }
        else
        {
            row = 1 + my_rand(randint) % (height - 1);
        }

        float x = col * cell_size + (cell_size - enemy_width) / 2.0f;
        float y = get_spawn_y(type, row, cell_size, enemy_height, height);

        if(enemy_spawn_valid(lvl, x, y, enemy_width, enemy_height, type, cell_size, width, height, player_x, player_y, player_width, player_height, next_enemy, enemies_type, enemies_x, enemies_y, enemies_spawned, enemies_alive))
        {
            spawn_x = x;
            spawn_y = y;
            return true;
        }
    }

    // if random attempts fail check the screen systematically
    for(int row = 1; row < height; row++)
    {
        if(type == 2 && row >= height - 1) continue;
        if(type == 6 && row != height - 1) continue;

        for(int col = first_col; col < first_col + screen_cols && col < width; col++)
        {
            float x = col * cell_size + (cell_size - enemy_width) / 2.0f;
            float y = get_spawn_y(type, row, cell_size, enemy_height, height);

            if(enemy_spawn_valid(lvl, x, y, enemy_width, enemy_height, type, cell_size, width, height, player_x, player_y, player_width, player_height, next_enemy, enemies_type, enemies_x, enemies_y, enemies_spawned, enemies_alive))
            {
                spawn_x = x;
                spawn_y = y;
                return true;
            }
        }
    }

    return false;
}

void manage_enemies(char lvl[][MAP_W], RenderWindow &window, int num_crawlers, int num_jumpers, int num_flying_insects, int num_leopards, int num_green_shooters, int num_tribal_warriors, int num_leaping_fish, int enemies_type[], float enemies_x[], float enemies_y[], float enemies_speed[], float enemies_jump_strength[], float enemies_velocityY[], bool enemies_alive[], bool enemies_spawned[], bool enemies_on_ground[], float enemies_jump_range[], float enemies_min_y[], float enemies_max_y[], Sprite enemies_sprites[], Texture crawler_texture[], Texture jumper_texture[], Texture insect_texture[], Texture leopard_texture[], Texture shooter_texture[], Texture warrior_texture[], Texture fish_texture[], Texture &bolt_texture, Texture &fireball_texture, int enemy_frame[], int enemy_timer[], bool enemies_attacking[], int shoot_timer[], float proj_x[], float proj_y[], float proj_speed[], bool proj_active[], Sprite proj_sprites[], float player_x, float player_y, int player_width, int player_height, const int cell_size, const int width, const int height, const float &gravity, float &terminal_Velocity, bool &initialized, int &randint, int &spawn_counter, int &next_enemy, int currentScreen, int screen_width)
{
    int num_enemies = num_crawlers + num_jumpers + num_flying_insects + num_leopards + num_green_shooters + num_tribal_warriors + num_leaping_fish;

    // initialize once
    if(!initialized)
    {
        randint = time(0);
        initialize_enemies(num_crawlers, num_jumpers, num_flying_insects, num_leopards, num_green_shooters, num_tribal_warriors, num_leaping_fish, enemies_type, enemies_x, enemies_y, enemies_speed, enemies_jump_strength, enemies_velocityY, enemies_alive, enemies_spawned, enemies_on_ground, enemies_jump_range, enemies_min_y, enemies_max_y, randint);
        initialized = true;
    }

    // spawn enemies one by one
    if(next_enemy < num_enemies && (next_enemy == 0 || spawn_counter >= 90))
    {
        int enemy_width, enemy_height;
        get_enemy_size(enemies_type[next_enemy], enemy_width, enemy_height);

        float spawn_x, spawn_y;

        if(find_enemy_spawn(lvl, enemies_type[next_enemy], spawn_x, spawn_y, enemy_width, enemy_height, cell_size, width, height, player_x, player_y, player_width, player_height, next_enemy, enemies_type, enemies_x, enemies_y, enemies_spawned, enemies_alive, randint, currentScreen * (screen_width / cell_size), screen_width / cell_size))
        {
            enemies_x[next_enemy] = spawn_x;
            enemies_y[next_enemy] = spawn_y;

            enemies_spawned[next_enemy] = true;
            enemies_alive[next_enemy] = true;

            // set the first frame scale and reset animation attack shooting state
            enemy_frame[next_enemy] = 0;
            enemy_timer[next_enemy] = 0;
            enemies_attacking[next_enemy] = false;
            shoot_timer[next_enemy] = 0;
            proj_active[next_enemy] = false;

            set_enemy_texture(enemies_sprites[next_enemy], enemies_type[next_enemy], 0, crawler_texture, jumper_texture, insect_texture, leopard_texture, shooter_texture, warrior_texture, fish_texture);
            enemies_sprites[next_enemy].setScale(2, 2);

            // flying insects hover up and down around where they spawned
            if(enemies_type[next_enemy] == 2)
            {
                enemies_min_y[next_enemy] = spawn_y - cell_size;
                enemies_max_y[next_enemy] = spawn_y + cell_size;

                if(enemies_min_y[next_enemy] < 0) enemies_min_y[next_enemy] = 0;
                if(enemies_max_y[next_enemy] > height * cell_size - enemy_height) enemies_max_y[next_enemy] = height * cell_size - enemy_height;
            }

            // fish max y is the water line they jump out of and fall back into
            if(enemies_type[next_enemy] == 6)
            {
                enemies_max_y[next_enemy] = spawn_y;
            }

            // projectile sprite of the shooters
            if(enemies_type[next_enemy] == 4)
            {
                proj_sprites[next_enemy].setTexture(bolt_texture);
                proj_sprites[next_enemy].setScale(2, 2);
            }
            else if(enemies_type[next_enemy] == 6)
            {
                proj_sprites[next_enemy].setTexture(fireball_texture);
                proj_sprites[next_enemy].setScale(2, 2);
            }

            next_enemy++;
            spawn_counter = 0;
        }
    }
    else if(next_enemy > 0 && spawn_counter < 90)
    {
        spawn_counter++;
    }

    // update and draw all living enemies
    float screen_left = currentScreen * screen_width;

    for(int i = 0; i < next_enemy; i++)
    {
        if(enemies_spawned[i] && enemies_alive[i])
        {
            int enemy_width, enemy_height;
            get_enemy_size(enemies_type[i], enemy_width, enemy_height);

            int map_width = width;
            bool fish_at_peak = false;

            // flying insects stay over the screen the player is on
            if(enemies_type[i] == 2)
            {
                if(enemies_x[i] < screen_left && enemies_speed[i] < 0)
                {
                    enemies_speed[i] = -enemies_speed[i];
                }
                else if(enemies_x[i] + enemy_width > screen_left + screen_width && enemies_speed[i] > 0)
                {
                    enemies_speed[i] = -enemies_speed[i];
                }
            }

            switch(enemies_type[i])
            {
                case 0:
                    move_crawler(lvl, enemies_x[i], enemies_y[i], enemies_speed[i], cell_size, enemy_height, enemy_width, map_width, height);
                    break;

                case 1:
                    move_jumper(lvl, enemies_x[i], enemies_y[i], enemies_speed[i], enemies_velocityY[i], enemies_on_ground[i], player_x, enemies_jump_strength[i], gravity, terminal_Velocity, cell_size, enemy_height, enemy_width, width, height);
                    break;

                case 2:
                    move_flying_insect(lvl, enemies_x[i], enemies_y[i], enemies_speed[i], enemies_velocityY[i], enemies_min_y[i], enemies_max_y[i], cell_size, enemy_height, enemy_width, map_width, height);
                    break;

                case 3:
                    move_leopard(lvl, enemies_x[i], enemies_y[i], enemies_speed[i], enemies_velocityY[i], enemies_on_ground[i], player_x, enemies_jump_strength[i], gravity, terminal_Velocity, cell_size, enemy_height, enemy_width, width, height, enemies_jump_range[i]);
                    break;

                case 4:
                    move_shooter(lvl, enemies_x[i], enemies_y[i], enemies_velocityY[i], enemies_on_ground[i], gravity, terminal_Velocity, cell_size, enemy_height, enemy_width, height);
                    break;

                case 5:
                    move_warrior(lvl, enemies_x[i], enemies_y[i], enemies_speed[i], enemies_velocityY[i], enemies_on_ground[i], player_x, player_y, gravity, terminal_Velocity, cell_size, enemy_height, enemy_width, map_width, height);
                    break;

                case 6:
                    fish_at_peak = move_fish(enemies_x[i], enemies_y[i], enemies_velocityY[i], enemies_on_ground[i], shoot_timer[i], enemies_max_y[i], enemies_jump_strength[i], gravity, enemy_width, player_x, enemies_jump_range[i]);
                    break;
            }

            // an enemy whose feet are below the bottom of the level is removed
            // it must be removed before it can do another horizontal move that would read outside the map
            if(enemies_y[i] + enemy_height > height * cell_size)
            {
                enemies_alive[i] = false;
                enemies_attacking[i] = false;
                continue;
            }

            // is the player inside this enemy attack range
            if(enemies_type[i] == 4 || enemies_type[i] == 6)
            {
                enemies_attacking[i] = in_line_of_fire(enemies_x[i], enemies_y[i], enemy_width, enemy_height, player_x, player_y, player_width, player_height, get_attack_range(enemies_type[i]));

                // a fish under water can not attack
                if(enemies_type[i] == 6 && enemies_on_ground[i])
                {
                    enemies_attacking[i] = false;
                }
            }
            else
            {
                enemies_attacking[i] = in_attack_range(enemies_x[i], enemies_y[i], enemy_width, enemy_height, player_x, player_y, player_width, player_height, get_attack_range(enemies_type[i]));
            }

            if(enemies_attacking[i])
            {
                // add player damage
            }

            // green shooter fires a bolt every 2 seconds while the player is in its line of fire
            if(enemies_type[i] == 4)
            {
                shoot_timer[i]++;

                if(enemies_attacking[i] && shoot_timer[i] >= 120 && !proj_active[i])
                {
                    fire_projectile(proj_x[i], proj_y[i], proj_speed[i], proj_active[i], 4, enemies_x[i], enemies_y[i], enemy_width, enemy_height, player_x);
                    shoot_timer[i] = 0;
                }
            }

            // leaping fish shoots a fireball at the top of its jump
            if(enemies_type[i] == 6 && fish_at_peak && !proj_active[i])
            {
                fire_projectile(proj_x[i], proj_y[i], proj_speed[i], proj_active[i], 6, enemies_x[i], enemies_y[i], enemy_width, enemy_height, player_x);
            }

            // animation next frame every 8 updates
            enemy_timer[i]++;

            if(enemy_timer[i] >= 8)
            {
                enemy_timer[i] = 0;
                enemy_frame[i] = (enemy_frame[i] + 1) % 3;
                set_enemy_texture(enemies_sprites[i], enemies_type[i], enemy_frame[i], crawler_texture, jumper_texture, insect_texture, leopard_texture, shooter_texture, warrior_texture, fish_texture);
            }

            // only draw enemies that are on the current screen and fish that are out of the water
            bool hidden_fish = (enemies_type[i] == 6 && enemies_on_ground[i]);

            if(!hidden_fish && enemies_x[i] + enemy_width > screen_left && enemies_x[i] < screen_left + screen_width)
            {
                // the pngs face right so a negative x scale flips them the position moves by the width
                float scale = 2;
                float draw_x = enemies_x[i] - screen_left;

                if(enemy_facing_left(enemies_type[i], enemies_x[i], enemies_y[i], enemy_width, enemies_speed[i], player_x, player_y))
                {
                    enemies_sprites[i].setScale(-scale, scale);
                    draw_x = draw_x + enemy_width;
                }
                else
                {
                    enemies_sprites[i].setScale(scale, scale);
                }

                enemies_sprites[i].setPosition(draw_x, enemies_y[i]);
                window.draw(enemies_sprites[i]);
            }
        }
    }

    // projectiles keep flying even if the enemy that shot them is gone
    for(int i = 0; i < next_enemy; i++)
    {
        if(proj_active[i])
        {
            move_projectile(lvl, proj_x[i], proj_y[i], proj_speed[i], proj_active[i], enemies_type[i], cell_size, width, height, screen_left, screen_width);

            if(proj_active[i])
            {
                int proj_width, proj_height;
                get_projectile_size(enemies_type[i], proj_width, proj_height);

                if(in_attack_range(proj_x[i], proj_y[i], proj_width, proj_height, player_x, player_y, player_width, player_height, 0))
                {
                    proj_active[i] = false;

                    // add player damage
                }
                else
                {
                    float scale = 2;
                    float draw_x = proj_x[i] - screen_left;

                    if(proj_speed[i] < 0)
                    {
                        proj_sprites[i].setScale(-scale, scale);
                        draw_x = draw_x + proj_width;
                    }
                    else
                    {
                        proj_sprites[i].setScale(scale, scale);
                    }

                    proj_sprites[i].setPosition(draw_x, proj_y[i]);
                    window.draw(proj_sprites[i]);
                }
            }
        }
    }
}

#endif
