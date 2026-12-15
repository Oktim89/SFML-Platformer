#include "Level0.h"

Level0::Level0()
{}

Level0::~Level0() {}

void Level0::init()
{
  // 0 = empty, 1 = solid
  font.loadFromFile("../Data/Fonts/OpenSans-Bold.ttf");
  negative.loadFromFile("../Data/Shaders/negative.frag", sf::Shader::Fragment);
  flash.loadFromFile("../Data/Shaders/White.frag", sf::Shader::Fragment);
  hg.loadFromFile("../Data/Shaders/hologram.frag", sf::Shader::Fragment);
  sf::Shader::bind(&hg);
  interact.init();
  interact.initSprite(
    idleSw,
    ("../Data/2D-Pixel-Art-Character-Template/Sword Idle/Player "
     "Sword Idle 48x48.png"));
  interact.getSprite()->setTextureRect(sf::IntRect(6, 0, 48, 48));
  interact.getSprite()->setOrigin(
    interact.getSprite()->getLocalBounds().width / 2,
    interact.getSprite()->getLocalBounds().height / 2);
  interact.getSprite()->setPosition(interact.box.getPosition());
  interact.getSprite()->setScale(3, 3);

  contKat.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Katana "
                       "Continuous Attack/player katana continuous attack "
                       "80x64.png");
  weaponSelect_1.init();
  weaponSelect_1.box.move(200, 0);
  weaponSelect_1.initSpriteTex(contKat);
  weaponSelect_1.getSprite()->setTextureRect(sf::IntRect(0, 0, 80, 60));
  weaponSelect_1.getSprite()->setScale(3, 3);
  weaponSelect_1.getSprite()->setPosition(weaponSelect_1.box.getPosition());
  weaponSelect_1.getSprite()->move(0, -95);
    enemies.init();
    enemies.mass = 70;
    enemies.tag  = "enemies";
    enemies.max_health = 100;
    enemies.health     = 100;
    enemies.is_dead    = false;
    coin_texture.loadFromFile("../Data/Images/kenney_pixelplatformer/Characters/"
                              "character_0001.png");
    for (int i=0; i<5;i++)
    {
      coins[i].initSpriteTex(coin_texture);
      coins[i].getSprite()->setPosition(17 * TILE_SIZE, 3 * TILE_SIZE);
      coins[i].getSprite()->setScale(2, 2);
    }
  
  for (int y = 0; y < 12; y++)
  {
    for (int x = 0; x < width; x++)
    {
      if (map[y][x] == 1)
      {
        createTile(x, y);
      }
    }
  }
  exit_door.init();
  exit_door.box.move(2000, 0);
  exit_door.box.setScale(1, 2);
  enemies.getSprite()->setPosition({ 1080 / 2.f + 800.f, 720 / 2.f });
  negative.setUniform("texture", sf::Shader::CurrentTexture);
  flash.setUniform("texture", sf::Shader::CurrentTexture);
  contKat.loadFromFile("../Data/2D-Pixel-Art-Character-Template/Katana "
                       "Continuous Attack/player katana continuous attack "
                       "80x64.png");
  hg.setUniform("texture", sf::Shader::CurrentTexture);
  hg.setUniform("time", t);

  hg.setUniform("hologramColor", sf::Glsl::Vec3(0.2f, 0.8f, 1.0f));
  hg.setUniform("alpha", 0.85f);

  hg.setUniform("distortAmp", 0.00f);
  hg.setUniform("distortSpeed", .05f);
  hg.setUniform("distortFreq", .01f);

  hg.setUniform("slDensity", 200.0f);
  hg.setUniform("slSpeed", 10.0f);

  hg.setUniform("flSpeed", 5.f);
  hg.setUniform("flAmp", 0.01f);
  sf::Vector2f size(contKat.getSize());
  hg.setUniform("t_size", sf::Glsl::Vec2(size));
  hg.setUniform("str", 1.5f);

  
  eButton.loadFromFile("../Data/Fonts/Keyboard Letters and Symbols.png");
  eButtonSprite.setTexture(eButton);
  eButtonSprite.setTextureRect(sf::IntRect(0, 0, 16, 16));
  eButtonSprite.setScale(3.5, 3.5);
  eButtonSprite.setPosition(505, 500);

  eButtonSprite2.setTexture(eButton);
  eButtonSprite2.setTextureRect(sf::IntRect(0, 0, 16, 16));
  eButtonSprite2.setScale(3.5, 3.5);
  eButtonSprite2.setPosition(870, 450);
  
  jButtonSprite.setTexture(eButton);
  jButtonSprite.setTextureRect(sf::IntRect(16, 0, 16, 16));
  jButtonSprite.setScale(3, 3);
  
  hit.loadFromFile("../Data/Audio/hit.wav");
  hurt.loadFromFile("../Data/Audio/hitHurt.wav");
  sound.setBuffer(hit);
  
  enemies.can_attack = true;
  //camera = window.getDefaultView();
  
}
void Level0::createTile(float x, float y)
{
  sf::RectangleShape tile;
  tile.setSize({ tileSize, tileSize });
  tile.setPosition(x * tileSize, y * tileSize);
  tile.setFillColor(sf::Color(100, 100, 100)); // placeholder

  tiles.push_back(tile);
}

void Level0::render(
  sf::RenderWindow& window, Player& player, ParticleSystem& particleSystem)
{
  for (sf::RectangleShape& tile : tiles)
  {
    window.draw(tile);
  }

  for (auto& c : coins)
  {
    window.draw(*c.getSprite());
  }
  window.draw(*enemies.getSprite());
  if (AABB(*player.getSprite(), *weaponSelect_1.getSprite()))
  {
    window.draw(eButtonSprite2);
  
  }
  if (AABB(*player.getSprite(), *interact.getSprite()))
  {
  
          window.draw(eButtonSprite);  
  }

 
  interact.render(window);
  weaponSelect_1.render(window);

  window.draw(*interact.getSprite(), &hg);
  window.draw(*weaponSelect_1.getSprite(), &hg);
  window.draw(jButtonSprite);
  if (hitStopActive && !player.can_damage && !player.is_rolling)
  {
    if (hitstopTimer >= hitstopDuration * 0.5f)
    {
      std::cout << "Flashing enemies\n";
      player.getSprite()->setColor(sf::Color::White);
      window.draw(*player.getSprite(), &flash);
    }
    else
    {
      window.draw(*player.getSprite(), &negative);
    }
    /*player.getSprite()->setColor(sf::Color::White);
      window.draw(*player.getSprite(), &negative);*/
  }
  else
  {
    window.draw(*player.getSprite());
  }

  if (hitStopActive && !enemies.can_damage && enemies.health > 0)
  {
    if (hitstopTimer >= hitstopDuration * 0.5f)
    {
      std::cout << "Flashing enemies\n";
      enemies.getSprite()->setColor(sf::Color::White);
      window.draw(*enemies.getSprite(), &flash);
    }
    else
    {
      window.draw(*enemies.getSprite(), &negative);
    }
  }
  else
  {
    window.draw(*enemies.getSprite());
  }
  enemies.renderHealthBar(window);

    for (auto& dmg : damageNumbers)
  {
    dmg.render(window);
  }
  window.draw(exit_door.box);
  particleSystem.render(window);
}

const std::vector<sf::RectangleShape>& Level0::getTiles() const
{
  return tiles;
}

void Level0::update(
  float dt, Player& player, ParticleSystem& particleSystem, sf::View& camera,
  sf::RenderWindow& window)
{
  jButtonSprite.setPosition(
    enemies.getSprite()->getPosition().x -25,
    enemies.getSprite()->getPosition().y - 100);
    if (!enemies.can_damage)
    {
      i_timer += dt;

      if (i_timer >= i_duration)
      {
        enemies.can_damage = true;
        i_timer          = 0;
      }
    }
  

  canHitStopTimer += dt;
  if (hitStopActive)
  {
    hitstopTimer += dt;

    if (hitstopTimer >= hitstopDuration)
    {
      hitStopActive   = false;
      hitstopTimer    = 0.f;
      canHitStopTimer = 0.f;
    }
    shakeTimer += dt;

    if (isShaking)
    {
      sf::Vector2f shakeOffset(0.f, 0.f);

      float progress = shakeTimer / shakeDuration;
      float strength = shakeMagnitude * (1.f - progress);

      float frequency = 20.f;

      float impulse = (1.f - progress);
      impulse *= impulse; // smoother falloff

      sf::Vector2f directional = shakeDirection * strength * impulse;

      float noiseX = PerlinNoise1D(shakeTimer * frequency);
      float noiseY = PerlinNoise1D((shakeTimer + 50.f) * frequency);

      sf::Vector2f noise = { noiseX, noiseY };
      noise *= noise_strength; // increase noise strength

      shakeOffset = noise;

      camera.setCenter(player.getSprite()->getPosition() + shakeOffset);
      window.setView(camera);

      if (shakeTimer >= shakeDuration)
      {
        isShaking  = false;
        shakeTimer = 0.f;
      }
    }
    if (shakeTimer >= shakeDuration)
    {
      isShaking  = false;
      shakeTimer = 0.f;
    }

    return;
  }


  
    enemies.rb_update(dt);
    enemies.getSprite()->move(enemies.velocity.x * dt, 0);
    enemies.updateHitBox();
  
  player.rb_update(dt);
  player.getSprite()->move(player.velocity.x * dt, 0);
  player.updateHitBox();

  player.canMove = true;
  for (auto& tile : getTiles())
  {
    if (GameObject::AABB(player.getHitbox(), tile.getGlobalBounds()))
    {
      sf::Vector2f push =
        GameObject::push(player.getHitbox(), tile.getGlobalBounds());

      player.getSprite()->move(push.x, 0);
      player.velocity.x = 0;

      player.updateHitBox();
    }

      if (GameObject::AABB(enemies.getHitbox(), tile.getGlobalBounds()))
      {
        sf::Vector2f push =
          GameObject::push(enemies.getHitbox(), tile.getGlobalBounds());
        enemies.getSprite()->move(push.x, 0);
        enemies.velocity.x = 0;
        enemies.updateHitBox();
      }
    
  }

  player.getSprite()->move(0, player.velocity.y * dt);

  
    enemies.getSprite()->move(0, enemies.velocity.y * dt);
    enemies.updateHitBox();
    enemies.onGround = false;
  

  player.updateHitBox();

  player.onGround = false;

  for (auto& tile : getTiles())
  {
    if (GameObject::AABB(player.getHitbox(), tile.getGlobalBounds()))
    {
      sf::Vector2f push =
        GameObject::push(player.getHitbox(), tile.getGlobalBounds());

      player.getSprite()->move(0, push.y);

      if (push.y < 0)
      {
        player.onGround = true;
      }

      player.velocity.y = 0;

      player.updateHitBox();
    }
   
    
      if (GameObject::AABB(enemies.getHitbox(), tile.getGlobalBounds()))
      {
        sf::Vector2f push =
          GameObject::push(enemies.getHitbox(), tile.getGlobalBounds());
        enemies.getSprite()->move(0, push.y);
        if (push.y < 0)
        {
          enemies.onGround = true;
        }
        enemies.velocity.y = 0;
        enemies.updateHitBox();
      }
    
  }

  
    enemies.updateHealthBar();
    if (GameObject::AABB(player.getAttackHitBox(), enemies.getHitbox()))
    {
      if (
        player.getAttackHitBox().width > 0 && player.is_attcking &&
        enemies.can_damage && enemies.health >= 0)
      {
        sf::Vector2f dir =
          enemies.getSprite()->getPosition() - player.getSprite()->getPosition();

        std::cout << "Attackimg";
        // normalize
        particleSystem.createParticles(enemies.getSprite()->getPosition());
        float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
        if (len != 0)
        {
          dir /= len;
        }

        shakeDirection = dir;
        enemies.getSprite()->move(dir.x * knockback, dir.y * knockback); // knockback
        // trigger shake
        if (canHitStopTimer >= canHitStopCooldown)
        {
          hitStopActive   = true;
          canHitStopTimer = 0.f;
          isShaking       = true;
          shakeTimer      = 0.f;
        }
        t       = clock.getElapsedTime().asSeconds();
        float s =std::sin(t) ;
        s= std::clamp(s, 0.5f, 2.0f);
        enemies.takeDamage(player.damage);
        noise_strength   = 20;
        enemies.can_damage = false;
       sound.setPitch(s);
        sound.setBuffer(hit);

        sound.play();
        damageNumbers.emplace_back(
          player.damage, enemies.getSprite()->getPosition(), font);
      }
    }

    if (GameObject::AABB(player.getHitbox(), enemies.getAttackBox()))
    {
      if (enemies.getAttackBox().width > 0 && enemies.is_attcking && player.can_damage)
      {
        sf::Vector2f dir =
          enemies.getSprite()->getPosition() - player.getSprite()->getPosition();

        std::cout << "Attackimg";
        // normalize
        float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
        if (len != 0)
        {
          dir /= len;
        }

        shakeDirection = -dir;
        player.getSprite()->move(
          -dir.x * 40.f, -(std::abs(dir.y)) * 40.f); // knockback
                                                     // trigger shake

        hitStopActive   = true;
        canHitStopTimer = 0.f;
        isShaking       = true;
        shakeTimer      = 0.f;
        noise_strength  = 20;

        sound.setBuffer(hurt);
        sound.play();
        player.takeDamage(10);
      }
    }
  

  t           = clock.getElapsedTime().asSeconds();
    hg.setUniform("time", t);
  sf::Uint8 r = static_cast<sf::Uint8>(std::sin(t * 3.0f) * 127 + 128);
  sf::Uint8 g = static_cast<sf::Uint8>(std::sin(t * 3.0f + 2) * 127 + 128);
  sf::Uint8 b = static_cast<sf::Uint8>(std::sin(t * 3.0f + 4) * 127 + 128);
  sf::Uint8 a = static_cast<sf::Uint8>(std::sin(t * 3.0f + 4) * 127 + 128);
  eButtonSprite.setColor(sf::Color(
    eButtonSprite.getColor().r,
    eButtonSprite.getColor().g,
    eButtonSprite.getColor().b,
    a));
  eButtonSprite2.setColor(sf::Color(
    eButtonSprite2.getColor().r,
    eButtonSprite2.getColor().g,
    eButtonSprite2.getColor().b,
    a));

  jButtonSprite.setColor(sf::Color(
    jButtonSprite.getColor().r,
    jButtonSprite.getColor().g,
    jButtonSprite.getColor().b,
    a));
  for (auto& dmg : damageNumbers)
  {
    dmg.text.setFillColor(sf::Color(200, r, b));
  }

  particleSystem.update(dt);
  particleSystem.healParticleUpdate(dt, player.getSprite()->getPosition());
  camera.setCenter(player.getSprite()->getPosition());
  window.setView(camera);
  player.playerUpdate(dt);

  for (auto& c : coins)
  {
    c.anim();
    if (AABB(*player.getSprite(), *c.getSprite()) and c.getSprite()->getColor().a>0) {

        c.getSprite()->setColor(sf::Color(0, 0, 0, 0));
      player.score += 10;
    }
      
  }


  
    enemies.update(dt, player);
  

  player.updateHealthBar();

  for (auto& dmg : damageNumbers)
  {
    dmg.update(dt);
  }

  damageNumbers.erase(
    std::remove_if(
      damageNumbers.begin(),
      damageNumbers.end(),
      [](const DamageNumber& d) { return !d.isAlive(); }),
    damageNumbers.end());
}


bool Level0::allEnemiesDead() {

    if (enemies.is_dead)
  {
      return true;
  
    
  }
  return true;


}
