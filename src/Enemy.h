#pragma once
#include "AnimationPlayer.h"
#include "RigidBody.h"
#include "Player.h"
class Enemy : public RigidBody
{
 public:
  Enemy();
  ~Enemy();
  enum class State
  {
    Idle,
    Run,
    Jump,
    Fall,
    Attack,
    Death
  };

  void init();
  void update(float dt);
  void startattack();

  AnimationPlayer animPlayer;
  void updateHitBox();
  void update(float dt, Player& playerPos);
  void renderHealthBar(sf::RenderWindow& window);
  void updateHealthBar();
  void setState(State newState);
  sf::FloatRect getHitbox();
  bool is_dead = false;
  int health = 50;
  int damage   = 5;
  void takeDamage(int damage);
  sf::FloatRect getAttackBox();
  bool can_damage = true;
  void updateAttackHitBox();
  float getDirection() { return (sprite->getScale().x) / 2; };
  sf::RectangleShape debugrect;
  bool is_attcking = false;
  bool can_attack  = false;
  int max_health   = 50;
  float canAttackCooldown = 1.3f;
 private:
  sf::Texture idleTex, runTex, jumpTex, fallTex, attackTex, deathTex, rangedTex;
  sf::FloatRect hitbox;
  sf::FloatRect footbox;
  sf::FloatRect attackHitbox;
  float i_timer    = 0.f;
  float i_duration = 0.5f;


  int pathIndex = 0;

  float pathTimer         = 0.f;
  float pathCooldown      = 0.2f;
  State currentState      = State::Idle;
  float speed             = 200.f;
  float jumpForce         = 120.f;
  float canAttackTimer    = 0.f;

  float detect_radius     = 300.f;
  sf::RectangleShape healthBar;
  sf::RectangleShape healthBarBack;
};
