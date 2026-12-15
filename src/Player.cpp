#include "Player.h"

Player::Player() {}

Player::~Player() {}


void Player::init() 
{
  /*case State::Attack:
      sprite->setTexture(attackTex);
      animPlayer.frameCount          = 9;
      animPlayer.width               = 80.f;
      animPlayer.height              = 60.f;
      animPlayer.frame_step          = 80.f;
      animPlayer.loop                = false;
      attackTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Katana Continuous Attack/player katana continuous attack 80x64.png");
      */


    for (int i=0; i < 3; i++)
    {
      healthPot[i].available = true;
      healthPot[i].cooldown  = 5.f;
      healthPot[i].timer     = 0.f;
    }
    tag = "player";
  healthPot[0].healthPot.setFillColor(sf::Color(255, 0, 0));
    healthPot[1].healthPot.setFillColor(sf::Color(255, 0, 0));
    healthPot[2].healthPot.setFillColor(sf::Color(255, 0, 0));
    healthPot[0].healthPot.setSize({ 10.f, 10.f });
    healthPot[1].healthPot.setSize({ 10.f, 10.f });
    healthPot[2].healthPot.setSize({ 10.f, 10.f });
    for (int i = 0; i < 3; i++)
    {
      healthPot[i].healthPot.setPosition({ 12.f + i * 36.f, 12.f });
    }
    sprite->setScale(2.f, 2.f);
  
    hitbox.height = 80.f;
  hitbox.width  = 48.f;
    
    hitbox.left   = sprite->getPosition().x - hitbox.width / 2;
  hitbox.top      = sprite->getPosition().y - hitbox.height / 2;
    
    attackHitbox.height = 60;
  attackHitbox.width  = 20;
    attackHitbox.left   = sprite->getPosition().x;
  attackHitbox.top      = sprite->getPosition().y; 
  debugrect.setPosition({ attackHitbox.left, attackHitbox.top });

  idleTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Idle/Player "
                       "Idle 48x48.png");
  runTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Run/player run "
                      "48x48.png");
  jumpTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Jump/player jump left 48x48-sheet.png");
  fallTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Jump/player new "
                       "jump 48x48.png");
  attackTex.loadFromFile(
      "../Data/2D-Pixel-Art-Character-Template/Katana Attack-Sheathe/player "
    "katana attack-sheathe 80x64.png");
  attackTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Sword Attack/player sword atk 64x64.png");
  rollTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Roll/Player Roll 48x48.png");
  
  contKat.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Katana "
                         "Continuous Attack/player katana continuous attack "
                         "80x64.png");
  runKat.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Katana Run/player katana run 48x48.png");
  sheaKat.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Katana "
                       "Attack-Sheathe/player "
                       "katana attack-sheathe 80x64.png");
  idleSw.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Sword Idle/Player Sword Idle 48x48.png");
  runSw.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Sword "
                      "Run/Player Sword Run 48x48.png");
  deathTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Death/Player "
                        "Death 64x64.png");
  footbox = getHitbox();
  footbox.top += footbox.height;
  footbox.height = 5.f;

  debugrect.setFillColor(sf::Color(255, 0, 255, 127));
  debugrect.setSize({ footbox.width, footbox.height });
  healthBarBack.setFillColor(sf::Color(100, 0, 0));
  healthBarBack.setSize({ 104.f, 14.f });
  healthBarBack.setPosition({ 10.f, 50.f });
  healthBar.setFillColor(sf::Color(255, 0, 0));
  healthBar.setSize({ 100.f, 50.f });
  healthBar.setPosition({ 12.f, 12.f });

  staminaBarBack.setFillColor(sf::Color(173/2, 216/2, 230/2));
  staminaBarBack.setSize({ 104.f, 14.f });
  staminaBarBack.setPosition({ 10.f, 50.f });

  staminaBar.setFillColor(sf::Color(100, 216, 255));
  staminaBar.setSize({ 100.f, 50.f });
  staminaBar.setPosition({ 12.f, 12.f });
  for (int i =0; i < 2; i++)
  {
    
    staminaBarDivider[i].setSize({ 20.f, 10.f });
    staminaBarDivider[i].setFillColor(sf::Color(173 / 3, 216 / 3, 230 /3));
  }
  font.loadFromFile("../Data/Fonts/OpenSans-Bold.ttf");
  score_text.setFont(font);
  score_text.setCharacterSize(30);
  score_text.setString("Score: " + std::to_string(score));

  

}

void Player::movement(float x) 
{

	sprite->move(x, 0);


}

void Player::changeLeft(bool val) 
{

	left = val;

}

void Player::changeRight(bool val) 
{

	right = val;


}

void Player::playerUpdate(float dt)
{

  if (health <= 0)
  {
    is_dead    = true;
    velocity.x = 0;
    setState(PlayerState::Death);
    animPlayer.playAnimation(*getSprite(), dt);
    return;
  }
  if (onGround && is_jumping)
    is_jumping = false;

  if (stamina >= staminaCost)
    staminaGrace = true;
  if (!is_attcking && !is_rolling)
  {
    if (left)
    {
      sprite->setScale(-2.f, 2.f);
      velocity.x = -speed;
      if (stamina < maxStamina)
      {
        stamina += (staminaCost / 10) * dt;
      }
       // Regenerate stamina while moving left
      
    }
    else if (right)
    {
      sprite->setScale(2.f, 2.f);
      velocity.x = speed;
      if (stamina < maxStamina)
      {
        stamina += (staminaCost / 10) * dt;
      }
    }
    else
    {
      velocity.x = 0;
      if (stamina < maxStamina)
      {
        stamina += staminaCost * dt;
      }
       // Regenerate stamina over time
    }
  }

  canAttackTimer += dt;
  if (is_attcking)
  {
    velocity.x = GameObject::lerp(velocity.x, 0.f, 0.1f);
    setState(PlayerState::Attack);

    if (animPlayer.finished)
    {
      is_attcking = false;
      canAttackTimer = 0.f;
      
    }
  }
  else if (is_rolling)
  {
    setState(PlayerState::Roll);
    can_damage = false;
    if (animPlayer.finished)
    {
      can_damage = true;
      is_rolling = false;
      
      velocity.x = 0;
    }
  
  }
  else if (!onGround && !is_rolling)
  {
    if (velocity.y > 0)
      setState(PlayerState::Fall);
    else
      setState(PlayerState::Jump);
  }
  else if (onGround)
  {
    if (left || right)
      setState(PlayerState::Run);
    else
      setState(PlayerState::Idle);
  }



  animPlayer.playAnimation(*getSprite(),dt);

  score_text.setString("Score: " + std::to_string(score));
  updateAttackHitBox();
  updateHitBox();
  if (!can_damage)
  {
    i_timer += dt;
    
    if (i_timer >= i_duration)
    {
      can_damage = true;
      i_timer    = 0.f;
    }
  
  }
}

void Player::Startjump()
{
  if (!onGround || is_jumping || is_rolling)
    return;
  /*if (stamina - 10 <= 0)
  {
    std::cout << "Not enough stamina to roll!" << std::endl;
    return;
  }*/
  onGround   = false;
  is_jumping = true;
  /*stamina -= 10;*/

  setState(PlayerState::Jump);
 
  
  applyForce({ 0.f, -jumpForce * 5 });
}

void Player::startRoll() {
  if (is_attcking || is_jumping)
    return;
  if (is_rolling)
    return;

  if (stamina==0)
  {
    std::cout << "Not enough stamina to roll!" << std::endl;
    return;
  }
    
     if (stamina - staminaCost <= 0 && staminaGrace)
  {
    stamina             = 0;
    is_rolling          = true;
    animPlayer.finished = false;
    sf::Vector2f slide;
    slide.x = getDirection() * 300;
    slide.y = 0;
    applyForce(slide);
    setState(PlayerState::Roll);
    staminaGrace = false; // Use up the grace
    
  }
  else if (stamina - staminaCost > 0)
  {
    is_rolling          = true;
    animPlayer.finished = false;
    sf::Vector2f slide;
    slide.x = getDirection() * 300;
    slide.y = 0;

    applyForce(slide);
    stamina -= 10;
    setState(PlayerState::Roll);
  }
  
}


bool Player::reducePotion() 
{
    
  if (healthPot[0].available)
  {
    
    healthPot[0].available = false;
    health += 20;
    if (health > maxHealth)
      health = maxHealth;
    std::cout << "Used health potion! Health: " << health << std::endl;
    return true;
  }
  else if (healthPot[1].available)
  {
    healthPot[1].available = false;
    health += 20;
    if (health > maxHealth)
      health = maxHealth;
    std::cout << "Used health potion! Health: " << health << std::endl;
    return true;
  }
  else if (healthPot[2].available)
  {
    healthPot[2].available = false;
    health += 20;
    if (health > maxHealth)
      health = maxHealth;
    std::cout << "Used health potion! Health: " << health << std::endl;
    return true;
  }
  else
  {
    std::cout << "No health potions available!" << std::endl;
    return false;
  }
  return false;

}

void Player::Startattack()
{
  if (is_attcking|| is_rolling|| select==0)
    return;
  if (canAttackTimer < canAttackCooldown)
  {
    return;
  }

  is_attcking         = true;
  animPlayer.finished = false;
  
  setState(PlayerState::Attack);


}

void Player::updateAttackHitBox() {

if (select == 2)
  {
  if (getDirection() < 0)
  {
    attackHitbox.left = sprite->getPosition().x - attackHitbox.width * 2;
    attackHitbox.top  = sprite->getPosition().y - attackHitbox.height / 2;
  }
  else
  {
    attackHitbox.left = sprite->getPosition().x + attackHitbox.width;
    attackHitbox.top  = sprite->getPosition().y - attackHitbox.height / 2;
  }
  }
  if (select == 1)
  {
    if (getDirection() < 0)
    {
      attackHitbox.left = sprite->getPosition().x - attackHitbox.width;
      attackHitbox.top  = sprite->getPosition().y - attackHitbox.height / 2;
    }
    else
    {
      attackHitbox.left = sprite->getPosition().x ;
      attackHitbox.top  = sprite->getPosition().y - attackHitbox.height / 2;
    }

  }

}

void Player::updateHitBox() {
    
     hitbox.left = sprite->getPosition().x - hitbox.width / 2;
  hitbox.top  = sprite->getPosition().y - hitbox.height / 2;

  footbox = getHitbox();
  footbox.top += footbox.height; 
  if (select == 2)
  {
    if (
      is_attcking && animPlayer.current_frame >= 2 &&
      animPlayer.current_frame <= 4)
    {
      attackHitbox.height = 60;
      attackHitbox.width  = 20;

      debugrect.setSize(attackHitbox.getSize());
      debugrect.setPosition({ attackHitbox.left, attackHitbox.top });
    }
    else
    {
      attackHitbox.width  = 0;
      attackHitbox.height = 0;
    }
  }
 
  if (select == 1)
  {
    if ((is_attcking && animPlayer.current_frame >= 0 &&
         animPlayer.current_frame <= 1))
    {
      attackHitbox.height = 20;
      attackHitbox.width  = 90;
      
      debugrect.setSize(attackHitbox.getSize());
      debugrect.setPosition({ attackHitbox.left, attackHitbox.top });
    }

    else if (
      (is_attcking && animPlayer.current_frame >= 4 &&
       animPlayer.current_frame <= 5))
    {
      attackHitbox.height = 20;
      attackHitbox.width  = 90;
      
      debugrect.setSize(attackHitbox.getSize());
      debugrect.setPosition({ attackHitbox.left, attackHitbox.top });
    }
    else
    {
      
      attackHitbox.width  = 0;
      attackHitbox.height = 0;
    }
  
  }
 
}

sf::FloatRect Player::getHitbox() {
  
  return hitbox;
}

void Player::setState(PlayerState newState)
{
  if (currentState == newState)
    return;

  currentState = newState;

  switch (currentState)
  {
    case PlayerState::Idle:
      
      if (select == 0 || select ==1)
      {
        sprite->setTexture(idleTex);
        animPlayer.frameCount = 10;
        animPlayer.width      = 48.f;
        animPlayer.height     = 40.f;
        animPlayer.frame_step = 48.f;
        animPlayer.loop       = true;
      }
      else if (select == 2)
      {
        sprite->setTexture(idleSw);
        animPlayer.frameCount = 10;
        animPlayer.width      = 44.f;
        animPlayer.height     = 40.f;
        animPlayer.frame_step = 48.f;
        animPlayer.loop       = true;
      }
      break;

    case PlayerState::Run:
      if (select == 0)
      {
        sprite->setTexture(runTex);
        animPlayer.frameCount = 8;
        animPlayer.width      = 48.f;
        animPlayer.height     = 40.f;
        animPlayer.frame_step = 48.f;
        animPlayer.loop       = true;
      }
      if (select == 1)
      {
        sprite->setTexture(runKat);
        animPlayer.frameCount = 8;
        animPlayer.width      = 44.f;
        animPlayer.height     = 40.f;
        animPlayer.frame_step = 48.f;
        animPlayer.loop       = true;

      }
      if (select == 2)
      {
        sprite->setTexture(runSw);
        animPlayer.frameCount = 8;
        animPlayer.width      = 44.f;
        animPlayer.height     = 40.f;
        animPlayer.frame_step = 48.f;
        animPlayer.loop       = true;
      
      
      }
    
      break;

    case PlayerState::Jump:
      sprite->setTexture(jumpTex);
      animPlayer.frameCount = 6;
      animPlayer.width      = 44.f;
      animPlayer.height     = 44.f;
      animPlayer.frame_step = 48.f;
      animPlayer.loop       = false;
      break;

    case PlayerState::Fall:
      sprite->setTexture(fallTex);
      animPlayer.frameCount = 6;
      animPlayer.width      = 48.f;
      animPlayer.height     = 48.f;
      animPlayer.frame_step = 48.f;
      animPlayer.loop       = false;
      break;

    case PlayerState::Attack:
      if (select == 2)
      {
        sprite->setTexture(attackTex);
        animPlayer.frameCount          = 6;
        animPlayer.width               = 64.f;
        animPlayer.height              = 60.f;
        animPlayer.frame_step          = 64.f;
        animPlayer.loop                = false;
        animPlayer.time_between_frames = 0.08f;
      }
      else if (select == 1)
      {
        sprite->setTexture(contKat);
        animPlayer.frameCount = 9;
        animPlayer.width      = 80.f;
        animPlayer.height     = 60.f;
        animPlayer.frame_step = 80.f;
        animPlayer.loop       = false;
      }
      
      break;
    case PlayerState::Roll:
      std::cout << "Rolliing" << std::endl;
      sprite->setTexture(rollTex);
      animPlayer.frameCount          = 7;
      animPlayer.width               = 48.f;
      animPlayer.height              = 40.f;
      animPlayer.frame_step          = 48.f;
      animPlayer.loop                = false;
      animPlayer.time_between_frames = 0.08f;
      break;
    case PlayerState::Death:
      sprite->setTexture(deathTex);
      animPlayer.frameCount          = 10;
      animPlayer.width               = 48.f;
      animPlayer.height              = 40.f;
      animPlayer.frame_step          = 48.f;
      animPlayer.loop                = false;
      animPlayer.time_between_frames = 0.16f;
      break;
  }

  // Reset animation ONCE
  animPlayer.current_frame = 0;
  
  // Fix origin after changing sprite sheet
  sprite->setOrigin(animPlayer.width / 2.f, animPlayer.height / 2.f);
}

sf::FloatRect Player::getAttackHitBox() {
    /*std::cout<< "Attack Hitbox: " << attackHitbox.left << ", " << attackHitbox.top << ", " << attackHitbox.width << ", "
            << attackHitbox.height << std::endl;*/
  return attackHitbox;
}

void Player::takeDamage(int damage)
{
  if (!can_damage)
    return;
  health -= damage;
  can_damage = false;
  std::cout << "Player took " << damage << " damage! Health: " << health
            << std::endl;
  if (health <= 0)
  {
    health = 0;
    std::cout << "Player is dead" << std::endl;
    
  }
}

void Player::updateHealthBar()
{
  float healthPercent = (health) / maxHealth;
   // Placeholder for stamina percentage
  healthBar.setSize({ 100.f * healthPercent, 10.f });
  healthBar.setPosition(
    sprite->getPosition().x - 500.f, sprite->getPosition().y - 300.f);
  healthBarBack.setPosition(
    sprite->getPosition().x - 502.f, sprite->getPosition().y - 302.f);
 // score_text.setPosition(,healthBar.getPosition().y)

  float staminaPercent = stamina / maxStamina;
  staminaBar.setSize({ 200.f * staminaPercent, 10.f });
  staminaBarBack.setSize({ 200.f, 10.f });
  staminaBar.setPosition(
    sprite->getPosition().x - 500.f, sprite->getPosition().y - 280.f);
  staminaBarBack.setPosition(
    sprite->getPosition().x - 502.f, sprite->getPosition().y - 282.f);
  for (int i = 0; i < 2; i++)
  {
    staminaBarDivider[i].setPosition(
      (sprite->getPosition().x - 500.f)+ (i* 40) + 20, sprite->getPosition().y - 280.f);
    
    
  }

  for (int i = 0; i < 3; i++)
  {
    healthPot[i].healthPot.setPosition(sprite->getPosition().x - 500.f + i * 36.f, sprite->getPosition().y - 250.f);
  }
}

void Player::renderHealthBar(sf::RenderWindow& window,sf::View& camera)
{
  window.draw(healthBarBack);
  window.draw(healthBar);
  window.draw(staminaBarBack);
  window.draw(staminaBar);
  score_text.setPosition(
    getSprite()->getPosition().x - score_text.getGlobalBounds().width -
      score_text.getLetterSpacing() + 500,
    sprite->getPosition().y -300);
  window.draw(score_text);
  //for (int i = 0; i < 2; ++i)
  //{
  //  window.draw(staminaBarDivider[i]);
  //}
  for (int i = 0; i < 3; ++i)
  {
    
    if (healthPot[i].available)
    {
      healthPot[i].healthPot.setFillColor(sf::Color(255, 0, 0));
    }
    else
    {
      healthPot[i].healthPot.setFillColor(sf::Color(100, 0, 0));
    }
    window.draw(healthPot[i].healthPot);
  }
}