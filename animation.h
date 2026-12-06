#ifndef ANIMATION_H
#define ANIMATION_H

#include <SFML/Graphics.hpp>
using namespace sf;

void load_player_animations(Texture walkTex[], Texture& jumpTex, Texture climbTex[], Texture crouchTex[])
{  walkTex[0].loadFromFile("Data/player_walk1.png");
   walkTex[1].loadFromFile("Data/player_walk2.png");
   walkTex[2].loadFromFile("Data/player_walk3.png");
   walkTex[3].loadFromFile("Data/player_walk4.png");

   jumpTex.loadFromFile("Data/player_jump.png");

   climbTex[0].loadFromFile("Data/player_climb1.png");
   climbTex[1].loadFromFile("Data/player_climb2.png");
   climbTex[2].loadFromFile("Data/player_climb3.png");
   climbTex[3].loadFromFile("Data/player_climb4.png");

   crouchTex[0].loadFromFile("Data/player_crouch1.png");
   crouchTex[1].loadFromFile("Data/player_crouch2.png");
   crouchTex[2].loadFromFile("Data/player_crouch3.png");
   crouchTex[3].loadFromFile("Data/player_crouch4.png");
}

void update_player_animation(Sprite& PlayerSprite, Texture& idleTex, Texture& duckTex, Texture walkTex[], Texture& jumpTex, Texture climbTex[], Texture crouchTex[], bool onGround, bool isLadder, int Pheight, int duckHeight,int& frame, int& timer)
{
    bool moving = Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A) || Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D);
    bool climbing = Keyboard::isKeyPressed(Keyboard::Up) || Keyboard::isKeyPressed(Keyboard::W) || Keyboard::isKeyPressed(Keyboard::Down) || Keyboard::isKeyPressed(Keyboard::S);

    bool animate = false;
    if (isLadder)
      animate = climbing;
    else if (onGround)
      animate = moving;

    // for every 6 frams
    if (animate)
    { timer++;
      if (timer >= 6)
        { timer = 0;
          frame = (frame + 1) % 4;
          }
    }
    else
    { timer = 0;
      if (!isLadder) 
        frame = 0;
    }

    // Pick the picture
    if (isLadder)
      PlayerSprite.setTexture(climbTex[frame], true);
    else if (!onGround)
      PlayerSprite.setTexture(jumpTex, true);
    else if (Pheight == duckHeight)
    { if (moving) 
       PlayerSprite.setTexture(crouchTex[frame], true);
      else      
       PlayerSprite.setTexture(duckTex, true);
    }
    else
    { if (moving) 
       PlayerSprite.setTexture(walkTex[frame], true);
      else      
       PlayerSprite.setTexture(idleTex, true);
    }

    // Keep the left-facing flip correct
    if (PlayerSprite.getScale().x < 0)
      PlayerSprite.setOrigin(PlayerSprite.getLocalBounds().width, 0);
    else
     PlayerSprite.setOrigin(0, 0);
}

#endif
