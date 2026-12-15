#pragma once
#include "AnimationPlayer.h"
#include "RigidBody.h"

class Player : public RigidBody
{
 public:
  Player();
  ~Player();

  void init();
  void movement(float x);
  void changeLeft(bool val);
  void changeRight(bool val);

  void playerUpdate(float dt);
  float getDirection() { return (sprite->getScale().x) / 2; };
  void Startjump();
  void startRoll();
  bool reducePotion();
  void Startattack();
  AnimationPlayer animPlayer;
  void updateAttackHitBox();
  void updateHitBox();
  void takeDamage(int damage);
  void updateHealthBar();
  void renderHealthBar(sf::RenderWindow& window, sf::View& camera);
  sf::FloatRect getHitbox();
  sf::FloatRect getAttackHitBox();
  sf::Font font;
  float speed     = 250.f;
  float jumpForce = 120.f;
  float health      = 100;
  float maxHealth   = 100;
  bool is_dead      = false;
  bool is_attcking = false;
  bool is_jumping  = false;
  bool is_rolling  = false;
  float staminaCost = 10.f;
  int damage        = 10;
  sf::Texture playerTexture;
  sf::FloatRect hitbox;
  sf::FloatRect attackHitbox;
  sf::FloatRect footbox;
  sf::FloatRect ledgebox;
  sf::RectangleShape debugrect;
  //Attack Cool down
  float canAttackTimer    = 0.f;
  float canAttackCooldown = .3f;

  
  struct healthPotion
  {
    bool available = true;
    float cooldown = 5.f;
    float timer    = 0.f;
    sf::RectangleShape healthPot;
  };
  std::vector<healthPotion> healthPot{ 3 };
  //Weapon Change
  int select      = 0;
  int score = 0;
  sf::Text score_text;

  bool canMove = true;
  bool can_damage = true;
 private:
  bool left  = false;
  bool right = false;
  float i_timer = 0.f;
  float i_duration = 0.8f;

 
  float offset = 10.f;

  // TEXTURES
  sf::Texture idleTex, runTex, jumpTex, fallTex, attackTex, rollTex,deathTex;
  sf::Texture runKat, contKat, sheaKat;
  sf::Texture idleSw, runSw;
  
  sf::RectangleShape healthBar;
  sf::RectangleShape healthBarBack;
  bool staminaGrace = true; // allows player to use remaining stamina if they
                            // don't have enough for a full roll, but only once
                            // until they rest

 

   sf::RectangleShape staminaBar;
  sf::RectangleShape staminaBarBack;
   sf::RectangleShape staminaBarDivider[2];
  float stamina = 20;
  float maxStamina = 20;
  enum class PlayerState
  {
    Idle,
    Run,
    Jump,
    Fall,
    Attack,
    Roll,
    Death
  };

  PlayerState currentState;

  void setState(PlayerState newState);
  
};