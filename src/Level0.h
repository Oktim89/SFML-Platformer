#pragma once
#include "GameObject.h"
#include "Enemy.h"
#include "Interactable.h"
#include "Player.h"
#include "DamageNumber.h"
#include"ParticleSystem.h"
#include "AnimationPlayer.h"

class Level0 : public GameObject
{
public:
  Level0();
  ~Level0();

  void init();
  void update(
    float dt, Player& player, ParticleSystem& particleSystem, sf::View& camera,
    sf::RenderWindow& window);
  bool allEnemiesDead();
  void render(
    sf::RenderWindow& window, Player& player, ParticleSystem& particleSystem);
  bool hitStopActive    = false;
  float hitstopTimer    = 0.f;
  float hitstopDuration = 0.3f; // Duration of hit stop in seconds
  sf::Texture idleSw;
  sf::Vector2f shakeDirection = { 0.f, 0.f };
    bool isShaking      = false;
  float shakeTimer    = 0.f;
  float shakeDuration = 0.2f;
  const std::vector<sf::RectangleShape>& getTiles() const;
  sf::Font font;
  sf::SoundBuffer hit;
  sf::SoundBuffer hurt;
  sf::Sound sound;
  float canHitStopTimer    = 0.f;
  float canHitStopCooldown = .5f;
  Interactable exit_door;
  Enemy enemies;

  sf::Clock clock;
  float knockback = 20.f;
  float t = 0.f;
  sf::Texture contKat;
  std::vector<DamageNumber> damageNumbers;
  int map[12][40] = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
      1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
      1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },

    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
      1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },

    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
      1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

    // small platform
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
      1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

    // another platform
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 1,
      1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

    // vertical wall section
    { 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },

    // mid ground
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },

    // climb section
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },

    // ground
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
      1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },

    // base (thicker ground)
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
      1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }
  };
 private:
  // Shaders
  sf::Shader negative;
  sf::Shader flash;
  sf::Shader hg;
  float TILE_SIZE = 64.f;

  std::vector<sf::RectangleShape> tiles;

  sf::Texture playerTexture;
  sf::Texture coin_texture;

  sf::Texture eButton;
  sf::Sprite eButtonSprite;
  sf::Sprite eButtonSprite2;

  sf::Texture jButton;
  sf::Sprite jButtonSprite;


  // Interactables
  Interactable weaponSelect_1;
  Interactable interact;
  Interactable coins[5];

  float noise_strength = 20;
  float i_timer        = 0.f;
  float i_duration     = 0.5f; 

  float shakeMagnitude = 5.f; // strength

  int width = 40;
  int height = 12;
  float tileSize = 64.f;

  
  void createTile(float x, float y);
};