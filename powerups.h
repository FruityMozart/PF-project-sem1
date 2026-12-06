#ifndef POWERUPS_H
#define POWERUPS_H
#include <SFML/Graphics.hpp>
#include <cstdlib>
using namespace sf;

void update_health_pickup(Clock& health_spawn_timer, bool& health_pickup_active, float& health_x, float& health_y, Sprite& health_pickup_sprite, int cell_size, int width)
{
    if(!health_pickup_active && health_spawn_timer.getElapsedTime().asSeconds() >= 10)
    {
        health_pickup_active = true;
        health_x = rand() % (width*cell_size - 64);
        health_y = rand() % (896 - 64); // Assuming the window height is 896, adjust as needed
        health_pickup_sprite.setPosition(health_x, health_y);
        health_spawn_timer.restart();
    }
    if(health_pickup_active && health_spawn_timer.getElapsedTime().asSeconds() >= 6 )
    {
        health_pickup_active = false;
    }
        
}
void health_bar()
{

}

void test_powerups()
{
    // abhi khali hai
}

#endif