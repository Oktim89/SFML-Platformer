#pragma once
#include "GameObject.h"
class Interactable: public GameObject
{
 public:
  Interactable();
  ~Interactable();
  void init();
  void render(sf::RenderWindow& window);
  void anim();
  float t =0.f;
  sf::Clock clock;
  
  sf::Text text;
  sf::Font font;
  sf::RectangleShape box;
  



};
