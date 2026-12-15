#include "AnimationPlayer.h"

AnimationPlayer::AnimationPlayer() {}

AnimationPlayer::~AnimationPlayer() {}

void AnimationPlayer::playAnimation(sf::Sprite& sprite, float dt)
{
  time += dt;

  if (time >= time_between_frames)
  {
    

    if (current_frame == frameCount - 1)
    {
      if (loop)
      {
        current_frame = 0;
      }
      else
      {
        finished = true;
        return;
      }
    }
    else
    {
      current_frame++;
      finished = false;
    }

    sprite.setTextureRect(
      sf::IntRect(current_frame * frame_step, 0, width, height));
    time = 0;
  }
  
}



