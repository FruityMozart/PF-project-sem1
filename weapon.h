#ifndef WEAPON_H
#define WEAPON_H

#include <SFML/Graphics.hpp>
#include "movement.h"      
using namespace sf;

void reset_weapons(int& currentWeapon, int& bulletsLeft, int& grenadesLeft, int& cooldown, int& whipTimer,bool bulletActive[], int maxBullets, int gState[], int maxGrenades)
{ currentWeapon = 0;
  bulletsLeft = 10;
  grenadesLeft = 3;
  cooldown = 0;
  whipTimer = 0;
  for (int i = 0; i < maxBullets; i++)
     bulletActive[i] = false;
  for (int i = 0; i < maxGrenades; i++) 
     gState[i] = 0;
}

// Change weapon (Q cycles, 1/2/3 choose directly)
void switch_weapon(int& currentWeapon, bool& qWasDown)
{ bool qDown = Keyboard::isKeyPressed(Keyboard::Q);
  if (qDown && !qWasDown)
    currentWeapon = (currentWeapon + 1) % 3;
    qWasDown = qDown;

    if (Keyboard::isKeyPressed(Keyboard::Num1))
      currentWeapon = 0;
    if (Keyboard::isKeyPressed(Keyboard::Num2))
      currentWeapon = 1;
    if (Keyboard::isKeyPressed(Keyboard::Num3)) 
      currentWeapon = 2;
}

// Use the selected weapon (F key)
void fire_weapon(int currentWeapon, bool facingLeft, float player_x, float player_y, int Pwidth, int Pheight,int& bulletsLeft, int& grenadesLeft, int& cooldown, int& whipTimer,float bulletX[], float bulletY[], float bulletDir[], bool bulletActive[], int maxBullets,float gX[], float gY[], float gVX[], float gVY[], int gFuse[], int gState[], int maxGrenades)
{ if (cooldown > 0) 
    cooldown--;
  if (whipTimer > 0)
     whipTimer--;

  if (!Keyboard::isKeyPressed(Keyboard::F) || cooldown > 0)
      return;

  float chestY = player_y + Pheight * 0.35f;

  if (currentWeapon == 0)                       // Laser Whip
    { whipTimer = 12;
      cooldown = 20;
    }
  else if (currentWeapon == 1)                  // .44 Magnum
    { if (bulletsLeft <= 0)
         return;
       for (int i = 0; i < maxBullets; i++)
        { if (!bulletActive[i])
            { bulletActive[i] = true;
              bulletDir[i] = facingLeft ? -1.0f : 1.0f;
              bulletX[i] = facingLeft ? player_x : player_x + Pwidth;
              bulletY[i] = chestY;
              bulletsLeft--;
              cooldown = 18;
                break;
            }
        }
    }
    else                                          // Grenade
    { if (grenadesLeft <= 0) return;
      for (int i = 0; i < maxGrenades; i++)
        { if (gState[i] == 0)
            { gState[i] = 1;
              gFuse[i] = 0;
              gX[i] = player_x + Pwidth / 2.0f;
              gY[i] = chestY;
              gVX[i] = facingLeft ? -8.0f : 8.0f;
              gVY[i] = -11.0f;
              grenadesLeft--;
              cooldown = 40;
                break;
            }
        }
    }
}


// Move bullets and grenades every frame
void update_weapons(char** lvl, int height, int width, int cell_size, float player_x,
                    float bulletX[], float bulletY[], float bulletDir[], bool bulletActive[], int maxBullets,
                    float gX[], float gY[], float gVX[], float gVY[], int gFuse[], int gState[], int maxGrenades)
{
    // Bullets: fly straight, stop on a wall or when far from the player
    for (int i = 0; i < maxBullets; i++)
    {
        if (!bulletActive[i]) continue;

        bulletX[i] += bulletDir[i] * 14.0f;

        int col = (int)bulletX[i] / cell_size;
        int row = (int)bulletY[i] / cell_size;

        if (bulletX[i] < 0 || col >= width || row < 0 || row >= height)
            bulletActive[i] = false;
        else if (isSolid(lvl[row][col]))
            bulletActive[i] = false;
        else if (bulletX[i] - player_x > 1152 || player_x - bulletX[i] > 1152)
            bulletActive[i] = false;
    }

    // Grenades: thrown in an arc, explode on a wall/floor or after 1.5 seconds
    for (int i = 0; i < maxGrenades; i++)
    {
        if (gState[i] == 1)
        {
            gVY[i] += 0.6f;
            gX[i] += gVX[i];
            gY[i] += gVY[i];
            gFuse[i]++;

            int col = (int)gX[i] / cell_size;
            int row = (int)gY[i] / cell_size;

            bool explode = false;
            if (gX[i] < 0 || col >= width)
                explode = true;
            else if (row >= 0 && row < height && isSolid(lvl[row][col]))
                explode = true;
            else if (gFuse[i] >= 90)
                explode = true;

            if (gY[i] > height * cell_size + 100)
                gState[i] = 0;                    // fell into a pit
            else if (explode)
            {
                gState[i] = 2;
                gFuse[i] = 0;                     // explosion lasts 20 frames
            }
        }
        else if (gState[i] == 2)
        {
            gFuse[i]++;
            if (gFuse[i] >= 20)
                gState[i] = 0;
        }
    }
}

// ---------------------------------------------------------------
// Damage this frame to ONE enemy (rectangle ex, ey, ew, eh).
// Call it once for every enemy later. Returns the HP to remove.
//   Whip: 5 HP (hits the moment it is swung)
//   Bullet: 10 HP     Grenade explosion: 40 HP (first frame of the blast)
// ---------------------------------------------------------------
int weapon_damage_to_enemy(float ex, float ey, float ew, float eh,
                           bool facingLeft, float player_x, float player_y, int Pwidth, int Pheight, int whipTimer,
                           float bulletX[], float bulletY[], bool bulletActive[], int maxBullets,
                           float gX[], float gY[], int gFuse[], int gState[], int maxGrenades)
{
    int damage = 0;

    // Laser Whip: short range in front of the player, only on the swing frame
    if (whipTimer == 12)
    {
        float wx = facingLeft ? player_x - 100 : player_x + Pwidth;
        float wy = player_y + Pheight * 0.2f;
        float ww = 100;
        float wh = Pheight * 0.5f;

        if (wx < ex + ew && wx + ww > ex && wy < ey + eh && wy + wh > ey)
            damage += 5;
    }

    // .44 Magnum bullets
    for (int i = 0; i < maxBullets; i++)
    {
        if (!bulletActive[i]) continue;

        if (bulletX[i] < ex + ew && bulletX[i] + 12 > ex && bulletY[i] < ey + eh && bulletY[i] + 4 > ey)
        {
            damage += 10;
            bulletActive[i] = false;
        }
    }

    // Grenade explosion (radius 96 pixels), damage only on its first frame
    for (int i = 0; i < maxGrenades; i++)
    {
        if (gState[i] == 2 && gFuse[i] == 0)
        {
            float nearestX = gX[i];
            if (nearestX < ex) nearestX = ex;
            if (nearestX > ex + ew) nearestX = ex + ew;
            float nearestY = gY[i];
            if (nearestY < ey) nearestY = ey;
            if (nearestY > ey + eh) nearestY = ey + eh;

            float dx = gX[i] - nearestX;
            float dy = gY[i] - nearestY;
            if (dx * dx + dy * dy <= 96.0f * 96.0f)
                damage += 40;
        }
    }

    return damage;
}

// ---------------------------------------------------------------
// Draw whip, bullets, grenades and explosions
// camX = currentScreen * screen_width  (world x -> screen x)
// ---------------------------------------------------------------
void draw_weapons(RenderWindow& window, float camX, bool facingLeft, float player_x, float player_y, int Pwidth, int Pheight, int whipTimer,
                  float bulletX[], float bulletY[], bool bulletActive[], int maxBullets,
                  float gX[], float gY[], int gFuse[], int gState[], int maxGrenades)
{
    if (whipTimer > 0)
    {
        RectangleShape whip(Vector2f(100, 6));
        whip.setFillColor(Color(0, 255, 255));
        float wx = facingLeft ? player_x - 100 : player_x + Pwidth;
        whip.setPosition(wx - camX, player_y + Pheight * 0.35f);
        window.draw(whip);
    }

    for (int i = 0; i < maxBullets; i++)
    {
        if (!bulletActive[i]) continue;
        RectangleShape bullet(Vector2f(12, 4));
        bullet.setFillColor(Color(255, 230, 0));
        bullet.setPosition(bulletX[i] - camX, bulletY[i]);
        window.draw(bullet);
    }

    for (int i = 0; i < maxGrenades; i++)
    {
        if (gState[i] == 1)
        {
            CircleShape g(8);
            g.setFillColor(Color(40, 120, 40));
            g.setOutlineColor(Color::Black);
            g.setOutlineThickness(2);
            g.setPosition(gX[i] - camX - 8, gY[i] - 8);
            window.draw(g);
        }
        else if (gState[i] == 2)
        {
            int fade = 255 - gFuse[i] * 12;
            if (fade < 0) fade = 0;
            CircleShape blast(96);
            blast.setFillColor(Color(255, 140, 0, fade));
            blast.setPosition(gX[i] - camX - 96, gY[i] - 96);
            window.draw(blast);
        }
    }
}

// ---------------------------------------------------------------
// Small helpers to build the HUD text (no string library needed)
// ---------------------------------------------------------------
int hud_add_text(char text[], int pos, const char word[])
{
    int i = 0;
    while (word[i] != '\0')
    {
        text[pos] = word[i];
        pos++;
        i++;
    }
    text[pos] = '\0';
    return pos;
}

int hud_add_number(char text[], int pos, int number)
{
    if (number >= 10)
    {
        text[pos] = '0' + (number / 10);
        pos++;
    }
    text[pos] = '0' + (number % 10);
    pos++;
    text[pos] = '\0';
    return pos;
}

// ---------------------------------------------------------------
// Weapon name and ammo at the top left of the screen
// ---------------------------------------------------------------
void draw_weapon_hud(RenderWindow& window, Font& font, int currentWeapon, int bulletsLeft, int grenadesLeft)
{
    char text[80];
    int pos = 0;
    text[0] = '\0';

    if (currentWeapon == 0)
    {
        pos = hud_add_text(text, pos, "WEAPON: LASER WHIP (unlimited)");
    }
    else if (currentWeapon == 1)
    {
        pos = hud_add_text(text, pos, "WEAPON: .44 MAGNUM   Bullets: ");
        pos = hud_add_number(text, pos, bulletsLeft);
        pos = hud_add_text(text, pos, "/10");
    }
    else
    {
        pos = hud_add_text(text, pos, "WEAPON: GRENADE   Left: ");
        pos = hud_add_number(text, pos, grenadesLeft);
        pos = hud_add_text(text, pos, "/3");
    }

    Text hud;
    hud.setFont(font);
    hud.setString(text);
    hud.setCharacterSize(28);
    hud.setFillColor(Color::White);
    hud.setOutlineColor(Color::Black);
    hud.setOutlineThickness(3);
    hud.setPosition(15, 10);
    window.draw(hud);
}

#endif
