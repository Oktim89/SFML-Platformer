
#ifndef PLATFORMER_GAME_H
#define PLATFORMER_GAME_H

#include <SFML/Graphics.hpp>
#include "GameObject.h"
#include "Player.h"
#include "AnimationPlayer.h"
#include "Level0.h"
#include "Level1.h"
#include "Level2.h"
#include "Level3.h"
#include "Enemy.h"
#include "PathFinding.h"
#include "DamageNumber.h"
#include"ParticleSystem.h"
#include "Interactable.h"
#define WINDOW_WIDTH 1080
#define WINDOW_HEIGHT 720


class Game
{
 public:
  Game(sf::RenderWindow& window);
  ~Game();
  bool init();
  void update(float dt);
  void render();
  void mouseClicked(sf::Event event);
  void keyPressed(sf::Event event);
  void keyReleased(sf::Event event);
  float PerlinNoise1D(float x);
  float gradient(int x);
  int hash1D(int x);
  void imageEdgeDetection(sf::Image& image);
  void reset();
  float fade(float t);

  float lerp(float v1, float v2, float t);
  sf::SoundBuffer hit;
  sf::SoundBuffer hurt;
  sf::Sound sound;

 
 private:
  sf::RenderWindow& window;
  sf::Texture playerTexture;
  sf::Texture contKat;
  Player player;
  Enemy enemies[4];
  sf::Image backgroundImage;
  sf::Texture backgroundTexture;
  sf::Sprite backgroundSprite;
  float canHitStopTimer    = 0.f;
  float canHitStopCooldown = .5f;
  std::vector<DamageNumber> damageNumbers;
  sf::Font font;
  sf::Text rules;


  sf::RectangleShape highlight_player;
 
  sf::Texture eButton;
  sf::Sprite eButtonSprite;
  sf::Sprite eButtonSprite2;
  //Interactables
  Interactable weaponSelect_1;
  Interactable interact;
  



  sf::Texture idleSw;
  sf::Vector2f shakeDirection = { 0.f, 0.f };

  //Shaders
  sf::Shader negative;
  sf::Shader flash;
  sf::Shader hg;
  //Levels
  Level0 level0;
  Level1 level1;
  Level2 level2;
  Level3 level3;


  float noise_strength = 20;
  float i_timer = 0.f;
  float i_duration = 0.5f; 
  
  bool hitStopActive    = false;
  sf::Text interactText;
  float hitstopTimer    = 0.f;
  float hitstopDuration = 0.3f; // Duration of hit stop in seconds
  sf::View camera;
  bool isShaking      = false;
  float shakeTimer    = 0.f;
  float shakeDuration = 0.2f;

  float shakeMagnitude = 5.f; // strength
  PathFinding pathfinding;
  sf::Clock clock;
  float t = 0.f;
  ParticleSystem particleSystem;
 static const int numSqaures = 10;
  struct Effect
  {
    sf::RectangleShape square;
    float timer = 0.f;
    float duration = 2.f;
    bool visible   = false;
    float maxWidth = WINDOW_WIDTH;
    float maxHeight = WINDOW_HEIGHT;

  };
  Effect effects[numSqaures][numSqaures];
  enum class GameState
  {
    Menu,
    Rules,
    Playing,
    Paused,
    GameOver,
    Victory,
    Exit
  };
  GameState state = GameState::Menu;


  enum class Levels
  {
      Level0,
      Level1,
      Level2,
      Level3
  
  
  };
  Levels levels = Levels::Level0;
  sf::Text score_text;
  int score = 0;
  sf::Text menuTitle;
  sf::Text menuPlay;
  sf::Text menuQuit;
  sf::Text menu_hint_text;
  sf::Text pause_menu_title_text;
  sf::Text pause_menu_text;
  sf::RectangleShape background;
  int menuIndex = 0;
  
  
};

#endif // PLATFORMER_GAME_H
