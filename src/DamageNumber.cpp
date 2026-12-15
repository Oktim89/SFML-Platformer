#include "DamageNumber.h"


DamageNumber::DamageNumber(int damage, sf::Vector2f pos, sf::Font& font)
{
  text.setFont(font);
  text.setString(std::to_string(damage));
  text.setCharacterSize(40);
  text.setFillColor(sf::Color::White);

  text.setPosition(pos);
  text.setOrigin(
    text.getLocalBounds().width / 2.f, text.getLocalBounds().height / 2.f);

  float randX = (std::rand() % 40 - 20); 
  velocity    = { randX, -120.f };
}

void DamageNumber::update(float dt)
{
  lifetime += dt;

  // apply movement
  velocity.y += gravity * dt; 
  text.move(velocity * dt);

  // fade out
  float alpha = 255.f * (1.f - (lifetime / maxLifetime));
  if (alpha < 0)
    alpha = 0;

  sf::Color color = text.getFillColor();
  color.a         = static_cast<sf::Uint8>(alpha);
  text.setFillColor(color);
}

void DamageNumber::render(sf::RenderWindow& window)
{
  window.draw(text);
}

bool DamageNumber::isAlive() const
{
  return lifetime < maxLifetime;
}