#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
class ParticleSystem
{
 public:
  ParticleSystem();
  ~ParticleSystem();
  void init();
  void createParticles(sf::Vector2f center);
  void createHealParticles(sf::Vector2f center);
  void healParticleUpdate(float dt ,sf::Vector2f target);
  void update(float dt);

  void render(sf::RenderWindow& window);

 private:
  float min_radius = 10.0f;
  float max_radius = 30.0f;
  float min_speed  = 50.0f;
  float max_speed  = 200.0f;

  struct particle
  {
    sf::Vector2f position;
    sf::RectangleShape particle_shape;
    sf::Vector2f velocity;
    float lifetime = 10.f;
    float age      = 0;
    float size;
    float fade_mult;
    bool is_finished = false;
  };

  std::vector<particle> particle_array;
  std::vector<particle> heal_particle_array;
};