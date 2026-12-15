#pragma once
#include <SFML/Graphics.hpp>

class DamageNumber
{
 public:
  DamageNumber(int damage, sf::Vector2f pos, sf::Font& font);

  void update(float dt);
  void render(sf::RenderWindow& window);

  bool isAlive() const;
  sf::Text text;

 private:
  sf::Vector2f velocity;

  float lifetime    = 0.f;
  float maxLifetime = 0.8f;

  float gravity = 200.f; // optional for arc
};