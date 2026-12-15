#pragma once
#ifndef PLATFORMER_GAMEOBJECT_H
#define PLATFORMER_GAMEOBJECT_H
#include <SFML/Graphics.hpp>
#include <cmath>
#include <deque>
#include <iostream>
#include <vector>
#include <SFML/Audio.hpp>
class GameObject
{
 public:
  GameObject();
  ~GameObject();
  bool initSprite(sf::Texture& texture, std::string filename);
  bool initSpriteTex(sf::Texture& texture);
  sf::Sprite* getSprite();
  static bool AABB(const sf::FloatRect sprite1, const sf::FloatRect sprite2);
  static bool AABB(GameObject& g1, GameObject& g2);
  static bool AABB(sf::Sprite& sprite1, sf::Sprite& sprite2);
  static bool AABB(sf::Sprite& sprite1, sf::RectangleShape& sprite2);
  static sf::Vector2f rotateVec(sf::Vector2f& v, float deg);
  static char
  overlap(const sf::FloatRect& sprite1, const sf::FloatRect& sprite2);
  static sf::Vector2f
  push(const sf::FloatRect& sprite1, const sf::FloatRect& sprite2);
  static bool SAT(sf::Sprite& sprite1, sf::Sprite& sprite2);
  static float lerp(float v1, float v2, float t);
  static void fitTextToBox(
    sf::Text& text, float boxW, float boxH, const sf::Vector2f& cellPos);
  static float radToDeg(float rad);
  static float degToRad(float deg);
  static float PerlinNoise1D(float x);
  static float gradient(int x);
  static int hash1D(int x);
  static float fade(float t);
  std::string tag;
  int layer = 0; // 1 is ground, 2 is player, 3 is enemy, 4 is projectiles, 5 is
                 // UI

 protected:
  sf::Sprite* sprite = nullptr;
};
#endif // PLATFORMER_GAMEOBJECT_H