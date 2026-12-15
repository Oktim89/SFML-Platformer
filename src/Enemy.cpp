#include "Enemy.h"

Enemy::Enemy() {}

Enemy::~Enemy() {}

void Enemy::init() {

	sprite->setScale(3.f, 3.f);
  
  
  hitbox.height = 120.f; // 3.f
  hitbox.width  = 120.f;  // 3.f
  hitbox.left   = sprite->getPosition().x - hitbox.width / 2;
  hitbox.top    = sprite->getPosition().y - hitbox.height / 2;
  footbox       = getHitbox();
  footbox.top += footbox.height;
  footbox.height = 5.f;
  idleTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Idle/Player "
                       "Idle 48x48.png");
  runTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Run/player run "
                      "48x48.png");
  jumpTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Jump/player "
                       "jump left 48x48-sheet.png");
  fallTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Jump/player "
                       "new "
                       "jump 48x48.png");
  attackTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Katana "
                         "Attack-Sheathe/player "
                         "katana attack-sheathe 80x64.png");
  deathTex.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Death/Player Death 64x64.png");
  attackHitbox.height = 30;
  attackHitbox.width  = 20;
  attackHitbox.left   = sprite->getPosition().x;
  attackHitbox.top    = sprite->getPosition().y;
   
  debugrect.setPosition({ attackHitbox.left, attackHitbox.top });
  healthBarBack.setFillColor(sf::Color(0, 200, 0));
  healthBarBack.setSize({ 104.f, 14.f });

  healthBar.setFillColor(sf::Color(0, 100, 0));
  healthBar.setSize({ 100.f, 10.f });



}

void Enemy::updateHitBox()
{
  hitbox.left = sprite->getPosition().x - hitbox.width / 2;
  hitbox.top  = sprite->getPosition().y - hitbox.height / 2;

  footbox = getHitbox();
  footbox.top += footbox.height;
  
 if (is_attcking && animPlayer.current_frame >= 2 && animPlayer.current_frame <= 4)
  {
    attackHitbox.height = 60;
    attackHitbox.width  = 120;

    debugrect.setSize(attackHitbox.getSize());
    debugrect.setPosition({ attackHitbox.left, attackHitbox.top });
  }
  else
  {
    attackHitbox.width  = 0;
    attackHitbox.height = 0;
  }
}

void Enemy::update(float dt,Player& player)
{
  
  sf::Vector2f playerPos = player.getSprite()->getPosition();
  if (health <= 0)
  {
    is_dead    = true;
    velocity.x = 0;
    setState(State::Death);
    animPlayer.playAnimation(*getSprite(), dt);
    can_damage = false;

    return;
  }
  else
  {
    canAttackTimer += dt;
    if (!is_attcking)
    {
      
      if (!onGround)
      {
        if (velocity.y > 0)
          setState(State::Fall);
        else
          setState(State::Jump);
      }
      if (std::abs(velocity.x) > 1.f)
        setState(State::Run);
      else
        setState(State::Idle);
     
    }
    if (is_attcking)
    {
     
      if (animPlayer.current_frame > 1)
      {
        sprite->setColor(sf::Color::White);
        animPlayer.time_between_frames = 0.08f;
      }
      else
      {
        sprite->setColor(sf::Color::Magenta);
        
        animPlayer.time_between_frames = .1f;
        
      }
    
    }
    if (is_attcking && (canAttackTimer >= canAttackCooldown))
    {     
      velocity.x = 0;
      
    
      if (animPlayer.finished)
      {
        std::cout << "Finished attack animation, can attack again after "
                     "cooldown.\n";
        is_attcking = false;

        setState(State::Idle);
        canAttackTimer = 0.f;
        
      }
      
    }
    if (onGround && !is_attcking)
    {
      float x_distance = playerPos.x - sprite->getPosition().x;
      float y_distance = playerPos.y - sprite->getPosition().y;
      float distance = std::sqrt(x_distance * x_distance + y_distance * y_distance);
       // detection radius
      if (distance <= detect_radius)
      {
       
        if (std::abs(detect_radius - distance) > 200.f && can_damage) // if close enough, attack
        {
          
          //startattack();
          if (canAttackTimer >= canAttackCooldown)
          {
            startattack();
           
          }
          velocity.x = 0;
          //canAttackTimer = 0.f;
        }
        else
        {
          if (std::abs(y_distance) < 50)
          {
            float direction = (x_distance > 0) ? 1.f : -1.f;
            sprite->setScale(direction * 3.f, 3.f);

            velocity.x = direction * speed;
          }
          else
          {
            setState(State::Idle);
            velocity.x = 0;
          }
          
          
        }
        
        
        
      }
     
    }
    
 
    
  }
  animPlayer.playAnimation(*getSprite(), dt);
  updateHitBox();
  updateAttackHitBox();
  rb_update(dt);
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

void Enemy::startattack()
{
  if (is_attcking)
    return;
  if (can_attack)
  {
    return;
  }
  is_attcking         = true;
  animPlayer.finished = false;
  sprite->setColor(sf::Color::White);

  setState(State::Attack);
}

void Enemy::setState(State newState)
{
  if (currentState == newState)
    return;

  currentState = newState;

  switch (currentState)
  {
    case State::Idle:
      sprite->setTexture(idleTex);
      animPlayer.frameCount = 10;
      animPlayer.width      = 48.f;
      animPlayer.height     = 40.f;
      animPlayer.frame_step = 48.f;
      animPlayer.loop       = true;
      break;

    case State::Run:
      sprite->setTexture(runTex);
      animPlayer.frameCount = 8;
      animPlayer.width      = 48.f;
      animPlayer.height     = 40.f;
      animPlayer.frame_step = 48.f;
      animPlayer.loop       = true;
      break;

    case State::Jump:
      sprite->setTexture(jumpTex);
      animPlayer.frameCount = 6;
      animPlayer.width      = 48.f;
      animPlayer.height     = 48.f;
      animPlayer.frame_step = 48.f;
      animPlayer.loop       = false;
      break;

    case State::Fall:
      sprite->setTexture(fallTex);
      animPlayer.frameCount = 6;
      animPlayer.width      = 48.f;
      animPlayer.height     = 48.f;
      animPlayer.frame_step = 48.f;
      animPlayer.loop       = false;
      break;

    case State::Attack:
      sprite->setTexture(attackTex);
      animPlayer.frameCount          = 10;
      animPlayer.width               = 80.f;
      animPlayer.height              = 60.f;
      animPlayer.frame_step          = 80.f;
      animPlayer.loop                = false;
      break;
    case State::Death:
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
  animPlayer.time_between_frames = 0.08f;

  // Fix origin after changing sprite sheet
  sprite->setOrigin(animPlayer.width / 2.f, animPlayer.height / 2.f);
}

sf::FloatRect Enemy::getHitbox()
{
  return hitbox;
}

void Enemy::takeDamage(int damage) {

    
    health -= damage;
  
  
  

}

sf::FloatRect Enemy::getAttackBox() {
  return attackHitbox;
}

void Enemy::updateAttackHitBox() {
  if (getDirection() < 0)//left
  {
    attackHitbox.left = sprite->getPosition().x - attackHitbox.width;
    attackHitbox.top  = sprite->getPosition().y - attackHitbox.height / 2;
  }
  else//right
  {
    
    attackHitbox.left = sprite->getPosition().x ;
    attackHitbox.top  = sprite->getPosition().y - attackHitbox.height / 2;
  }


}

void Enemy::updateHealthBar()
{
  float healthPercent = static_cast<float>(health) / max_health;
  healthBar.setSize({ 100.f * healthPercent, 10.f });
  healthBar.setPosition(
    sprite->getPosition().x - 40.f, sprite->getPosition().y - 50.f);
  healthBarBack.setPosition(
    sprite->getPosition().x - 40.f, sprite->getPosition().y - 50.f);

  
}

void Enemy::renderHealthBar(sf::RenderWindow& window)
{
  if (health >= max_health)
  {
    return;
  }
  if (health <= 0)
  {
    return;
  }
  window.draw(healthBarBack);
  window.draw(healthBar);
  
}