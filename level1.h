#ifndef LEVEL1_H
#define LEVEL1_H

#include <SFML/Graphics.hpp>
using namespace sf;

const int LVL1_WIDTH = 100; // Wider level (100 * 64 = 6400 pixels)

void init_level1(char lvl[][LVL1_WIDTH], int height)
{
    for (int i = 0; i < height; i++)
        for (int j = 0; j < LVL1_WIDTH; j++)
            lvl[i][j] = ' ';

    // Bottom floor across the entire wide level
    for (int j = 0; j < LVL1_WIDTH; j++)
        lvl[13][j] = '#';

    // ladder and platform 
    for (int i = 8; i <= 12; i++)
        lvl[i][5] = 'H';

    for (int j = 22; j <= 28; j++)
        lvl[10][j] = '#';
}
void update_camera(RenderWindow& window, View& camera, Sprite& bgSprite, Texture& bgTex2, bool& bgChanged, float player_x, int Pwidth, int screen_x, int screen_y, int cell_size)
{
    if (!bgChanged)
    {
        bgSprite.setTexture(bgTex2, true);
        bgSprite.setScale((float)screen_x / bgTex2.getSize().x, (float)screen_y / bgTex2.getSize().y);
        bgChanged = true;
    }
  


    float level_pixel_width = LVL1_WIDTH * cell_size;
    float half_screen = screen_x / 2.0f;

    // Center camera on player, clamped to left and right level edges
    float cam_x = player_x + (Pwidth / 2.0f);
    if (cam_x < half_screen) cam_x = half_screen;
    if (cam_x > level_pixel_width - half_screen) cam_x = level_pixel_width - half_screen;

    camera.setCenter(cam_x, screen_y / 2.0f);
    window.setView(camera);

    // Keep background 
    bgSprite.setPosition(cam_x - half_screen, 0);
}
void show_level1_screen(RenderWindow& window, Font& font, int screen_x, int screen_y)
{
    Text levelText;
    levelText.setFont(font);
    levelText.setString("LEVEL 1");
    levelText.setCharacterSize(60);
    levelText.setFillColor(Color::White);

    FloatRect bounds = levelText.getLocalBounds();
    levelText.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    levelText.setPosition(screen_x / 2.0f, screen_y / 2.0f);

    window.clear(Color::Black);
    window.draw(levelText);
    window.display();
    sleep(seconds(2.0f));
}
int my_rand(unsigned int& seed)
{
    seed = seed * 1103515245 + 12345;
    return (seed / 65536) % 32768;
}
void generate_bridges(char lvl[][LVL1_WIDTH], int height, unsigned int seed)
{   
    // remove old platforms
    for (int i = 0; i < height; i++)
        for (int j = 0; j < LVL1_WIDTH; j++)
            if (lvl[i][j] == '#') lvl[i][j] = ' ';

    int row = 12;
    int col = 8;
    bool first = true;

    while (col < LVL1_WIDTH - 4)
    {
        int len = first ? 8 : 4 + my_rand(seed) % 4;   
        first = false;

        for (int j = col; j < col + len && j < LVL1_WIDTH; j++)
            lvl[row][j] = '#';

        col += len + 2 + my_rand(seed) % 2;           
        row += (my_rand(seed) % 3) - 1;              
        if (row < 9) row = 9;
        if (row > 12) row = 12;
    }
}


#endif

