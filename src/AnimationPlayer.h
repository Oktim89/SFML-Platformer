#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
class AnimationPlayer
{
	public:
  AnimationPlayer();
   ~AnimationPlayer();
  void playAnimation(sf::Sprite& sprite, float dt);
  
 
   bool isPlaying = false;
  bool loop      = false;
   bool finished  = false;

  int frameCount   = 10;
  float width      = 48.f;
  float height     = 48.f;
  float frame_step = 48.f;
  float time_between_frames = 0.064f;
  int current_frame         = 0;
 private:
   sf::Clock clock;
  float time = 0.f;
   

};
