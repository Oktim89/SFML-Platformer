#include "ParticleSystem.h"

ParticleSystem::ParticleSystem() {}

ParticleSystem::~ParticleSystem() {}

void ParticleSystem::createParticles(sf::Vector2f center)
{
  const int count = 10;

  for (int i = 0; i < count; i++)
  {
    particle p;
    float radius =
      min_radius + static_cast<float>(rand()) /
                     (static_cast<float>(RAND_MAX / (max_radius - min_radius)));
    float angle    = rand() % 360;
    float angleRad = angle * 3.14159265f / 180.f;
    float speed =
      min_speed + static_cast<float>(rand()) /
                    (static_cast<float>(RAND_MAX / (max_speed - min_speed)));
    p.position = center + sf::Vector2f{ std::cos(angleRad) * radius,
                                        std::sin(angleRad) * radius };
    p.velocity = { std::cos(angleRad) * speed, std::sin(angleRad) * speed };

    p.age         = 0.f;
    p.lifetime    = 1.f;
    p.is_finished = false;

    p.particle_shape.setSize({ 4.f, 4.f });
    p.particle_shape.setOrigin({ 2.f, 2.f });
    p.particle_shape.setPosition(p.position);
    p.particle_shape.setFillColor(sf::Color::Red);

    particle_array.push_back(p);
  }
}

void ParticleSystem::createHealParticles(sf::Vector2f center) {
  const int count = 15;

  for (int i = 0; i < count; i++)
  {
    particle p;
    float radius =
      min_radius + static_cast<float>(rand()) /
                     (static_cast<float>(RAND_MAX / (max_radius - min_radius)));
    float angle    = rand() % 360;
    float angleRad = angle * 3.14159265f / 180.f;
    float speed =
      min_speed + static_cast<float>(rand()) /
                    (static_cast<float>(RAND_MAX / (max_speed - min_speed)));
    p.position = center + sf::Vector2f{ std::cos(angleRad) * radius,
                                        std::sin(angleRad) * radius };
    p.velocity = { std::cos(angleRad) * speed, std::sin(angleRad) * speed };

    p.age         = 0.f;
    p.lifetime    = 2.f;
    p.is_finished = false;

    p.particle_shape.setSize({ 4.f, 4.f });
    p.particle_shape.setOrigin({ 2.f, 2.f });
    p.particle_shape.setPosition(p.position);
    p.particle_shape.setFillColor(sf::Color::Green);

    heal_particle_array.push_back(p);
  }

}

void ParticleSystem::healParticleUpdate(float dt, sf::Vector2f target) {

    if (heal_particle_array.empty())
    {
      return;
    }


     for (auto& p : heal_particle_array)
    {
      if (p.is_finished)
      {
        continue;
      }
    
      
      p.age += dt;
      sf::Vector2f to_target = target - p.position;
      
      {
        p.velocity += to_target * 5.f * dt;
        p.velocity *= 0.98f;
        p.position += p.velocity * dt;
      }
      
      
      // p.velocity += sf::Vector2f(0.f, 300.f) * dt;
      p.particle_shape.setPosition(p.position);

      float life_ratio = 1.f - (p.age / p.lifetime);

      sf::Color color = p.particle_shape.getFillColor();
      color.a         = static_cast<sf::Uint8>(life_ratio * 255.f);
      p.particle_shape.setFillColor(color);
      if (p.age >= p.lifetime)
      {
        p.is_finished = true;
      }
      heal_particle_array.erase(
        std::remove_if(
          heal_particle_array.begin(),
          heal_particle_array.end(),
          [](const particle& p) { return p.is_finished; }),
        heal_particle_array.end());
    }
}

void ParticleSystem::init()
{
  particle_array.clear();
  heal_particle_array.clear();
}

void ParticleSystem::update(float dt)
{
  if (particle_array.empty())
  {
    return;
  }
  for (auto& p : particle_array)
  {
    if (p.is_finished)
    {
      continue;
    }
    p.position += p.velocity * dt;
    p.age += dt;
    p.velocity *= 0.98f;
    // p.velocity += sf::Vector2f(0.f, 300.f) * dt;
    p.particle_shape.setPosition(p.position);

    float life_ratio = 1.f - (p.age / p.lifetime);

    sf::Color color = p.particle_shape.getFillColor();
    color.a         = static_cast<sf::Uint8>(life_ratio * 255.f);
    p.particle_shape.setFillColor(color);
    if (p.age >= p.lifetime)
    {
      p.is_finished = true;
    }
    particle_array.erase(
      std::remove_if(
        particle_array.begin(),
        particle_array.end(),
        [](const particle& p) { return p.is_finished; }),
      particle_array.end());
  }
}

void ParticleSystem::render(sf::RenderWindow& window)
{
  for (auto& p : particle_array)
  {
    window.draw(p.particle_shape, sf::BlendAdd);
  }

  for (auto& p : heal_particle_array)
  {
    window.draw(p.particle_shape);
  }
}