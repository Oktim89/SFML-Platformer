#pragma once
#include "AnimationPlayer.h"
#include "DamageNumber.h"
#include "Enemy.h"
#include "GameObject.h"
#include "Interactable.h"
#include "ParticleSystem.h"
#include "Player.h"

class Level3 : public GameObject
{
 public:
  Level3();
  ~Level3();
  void render(
    sf::RenderWindow& window, Player& player, ParticleSystem& particleSystem);
  void init();
  void update(
    float dt, Player& player, ParticleSystem& particleSystem, sf::View& camera,
    sf::RenderWindow& window);
  void render(sf::RenderWindow& window);
  const std::vector<sf::RectangleShape>& getTiles() const;
  Enemy enemies[6];
  bool hitStopActive    = false;
  float hitstopTimer    = 0.f;
  float hitstopDuration = 0.3f; // Duration of hit stop in seconds
  sf::Texture idleSw;
  sf::Vector2f shakeDirection = { 0.f, 0.f };
  bool isShaking              = false;
  float shakeTimer            = 0.f;
  float shakeDuration         = 0.2f;
  bool allEnemiesDead();
  std::vector<Enemy> boss;
  sf::Font font;
  sf::SoundBuffer hit;
  sf::SoundBuffer hurt;
  sf::Sound sound;
  float canHitStopTimer    = 0.f;
  float canHitStopCooldown = .5f;
  Interactable exit_door;
  Interactable start_door;

  sf::Clock clock;
  float t = 0.f;
  sf::Texture contKat;
  std::vector<DamageNumber> damageNumbers;

 private:
  // Shaders
  sf::Shader negative;
  sf::Shader flash;
  sf::Shader hg;

  sf::Texture playerTexture;

  sf::Texture eButton;
  sf::Sprite eButtonSprite;
  sf::Sprite eButtonSprite2;
  // Interactables
  Interactable weaponSelect_1;
  Interactable interact;
  Interactable coins[5];
  sf::Texture coin_texture;
  float noise_strength = 20;
  float i_timer        = 0.f;
  float i_duration     = 0.5f;

  float shakeMagnitude = 5.f; // strength
  int map[18][30]      = {    // 0
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 1
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 2
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 3
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 4
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 5
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 6
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 7
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 8
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 9
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1 },

                      // 10
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
                             1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 11
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 12
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 13
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 14
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 15
                      { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },

                      // 16
                      { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                             1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },

                      // 17
                      { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                             1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }
  };
  int width       = 30;
  int height      = 18;
  float tileSize  = 64.f;
  float TILE_SIZE = 64.f;
  bool current    = true;

 private:
  struct tileShape
  {
    sf::RectangleShape tile;
    int type = 0;
  };
  std::vector<sf::RectangleShape> tiles;
  std::vector<sf::RectangleShape> spikes;

  void createTile(float x, float y);
  void createSpike(float x, float y);
};
