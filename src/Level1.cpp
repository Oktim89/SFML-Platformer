#include "Level1.h"

Level1::Level1() {}

Level1::~Level1() {}

void Level1::init()
{
  font.loadFromFile("../Data/Fonts/OpenSans-Bold.ttf");


  negative.loadFromFile("../Data/Shaders/negative.frag", sf::Shader::Fragment);
  flash.loadFromFile("../Data/Shaders/White.frag", sf::Shader::Fragment);
  hg.loadFromFile("../Data/Shaders/hologram.frag", sf::Shader::Fragment);
  start_door.init();
  exit_door.init();
  // 0 = empty, 1 = solid
  for (auto& enemy : enemies)
  {
    enemy.initSprite(
      playerTexture,
      "../Data/2D-Pixel-Art-Character-Template/Idle/Player Idle 48x48.png");
    enemy.init();
    enemy.mass = 70;
    enemy.tag  = "enemy";
    enemy.is_dead = false;
  }
  for (int y = 0; y < height; y++)
  {
    for (int x = 0; x < width; x++)
    {
      if (map[y][x] == 1)
      {
        createTile(x, y);
      }
      if (map[y][x] == 2)
      {
        createSpike(x, y);
      }
    }
  }
  coin_texture.loadFromFile("../Data/Images/kenney_pixelplatformer/Characters/"
                            "character_0001.png");
 // 1. Early pressure (teaches player to react)
  enemies[0].getSprite()->setPosition(4 * TILE_SIZE, 9 * TILE_SIZE);

  // 2. Near first platform jump
  enemies[1].getSprite()->setPosition(6 * TILE_SIZE, 7 * TILE_SIZE);

  // 3. Mid-air platform guard
  enemies[2].getSprite()->setPosition(10 * TILE_SIZE, 7 * TILE_SIZE);

  // 4. After vertical wall (punishes bad jumps)
  enemies[3].getSprite()->setPosition(9 * TILE_SIZE, 5 * TILE_SIZE);

  // 5. Late-stage pressure
  enemies[4].getSprite()->setPosition(14 * TILE_SIZE, 9 * TILE_SIZE);

  // 6. Near exit (final check)
  enemies[5].getSprite()->setPosition(17 * TILE_SIZE, 3 * TILE_SIZE);

  for (int i = 0; i < 5; i++)
  {
    coins[i].initSpriteTex(coin_texture);
    coins[i].getSprite()->setPosition(17 * TILE_SIZE * (i + 1), i *(i+2)* TILE_SIZE);
    coins[i].getSprite()->setScale(2, 2);
  }
  coins[0].getSprite()->setPosition(
    17 * TILE_SIZE,   5*TILE_SIZE);
  coins[1].getSprite()->setPosition(20 * TILE_SIZE, 9 * TILE_SIZE);

    coins[2].getSprite()->setPosition(18 * TILE_SIZE, 5 * TILE_SIZE);
  start_door.box.setPosition(3 * TILE_SIZE, 14 * TILE_SIZE);
  exit_door.box.setPosition(3 * TILE_SIZE, 5 * TILE_SIZE);
  exit_door.box.setFillColor(sf::Color::Red);
  negative.setUniform("texture", sf::Shader::CurrentTexture);
  flash.setUniform("texture", sf::Shader::CurrentTexture);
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


  hit.loadFromFile("../Data/Audio/hit.wav");
  hurt.loadFromFile("../Data/Audio/hitHurt.wav");
  sound.setBuffer(hit);
}
void Level1::createTile(float x, float y)
{
  sf::RectangleShape tile;
  tile.setSize({ tileSize, tileSize });
  tile.setPosition(x * tileSize, y * tileSize);
  tile.setFillColor(sf::Color(100, 100, 100)); // placeholder

  tiles.push_back(tile);
}

void Level1::createSpike(float x, float y)
{
  sf::RectangleShape spike;
  spike.setSize({ tileSize, tileSize });
  spike.setPosition(x * tileSize, y * tileSize);
  spike.setFillColor(sf::Color(255, 100, 100)); // placeholder

  spikes.push_back(spike);
}

void Level1::render(
  sf::RenderWindow& window, Player& player, ParticleSystem& particleSystem)
{
  for (sf::RectangleShape& tile : tiles)
  {
    window.draw(tile);
  }

  window.draw(start_door.box);
  window.draw(exit_door.box);
  for (auto& c : coins)
  {
    window.draw(*c.getSprite());
  }



  if (hitStopActive && !player.can_damage && !player.is_rolling)
  {
    if (hitstopTimer >= hitstopDuration * 0.5f)
    {
      std::cout << "Flashing enemy\n";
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

  for (auto& enemy : enemies)
  {
    if (hitStopActive && !enemy.can_damage && enemy.health > 0)
    {
      if (hitstopTimer >= hitstopDuration * 0.5f)
      {
        std::cout << "Flashing enemy\n";
        enemy.getSprite()->setColor(sf::Color::White);
        window.draw(*enemy.getSprite(), &flash);
      }
      else
      {
        window.draw(*enemy.getSprite(), &negative);
      }
    }
    else
    {
      window.draw(*enemy.getSprite());
    }
    enemy.renderHealthBar(window);
  }

  for (auto& dmg : damageNumbers)
  {
    dmg.render(window);
  }

  particleSystem.render(window);
}

const std::vector<sf::RectangleShape>& Level1::getTiles() const
{
  return tiles;
}

void Level1::update(
  float dt, Player& player, ParticleSystem& particleSystem, sf::View& camera,
  sf::RenderWindow& window)
{


    
        {
    for (auto& enemy : enemies)
    {
      if (!enemy.can_damage)
      {
        i_timer += dt;
        if (i_timer >= i_duration)
        {
          enemy.can_damage = true;
          i_timer          = 0;
        }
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


    for (auto& enemy : enemies)
    {
      enemy.rb_update(dt);
      enemy.getSprite()->move(enemy.velocity.x * dt, 0);
      enemy.updateHitBox();
    }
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
      for (auto& enemy : enemies)
      {
        if (GameObject::AABB(enemy.getHitbox(), tile.getGlobalBounds()))
        {
          sf::Vector2f push =
            GameObject::push(enemy.getHitbox(), tile.getGlobalBounds());
          enemy.getSprite()->move(push.x, 0);
          enemy.velocity.x = 0;
          enemy.updateHitBox();
        }
      }
    }

    player.getSprite()->move(0, player.velocity.y * dt);
    for (auto& enemy : enemies)
    {
      enemy.getSprite()->move(0, enemy.velocity.y * dt);
      enemy.updateHitBox();
      enemy.onGround = false;
    }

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
      for (auto& enemy : enemies)
      {
        if (GameObject::AABB(enemy.getHitbox(), tile.getGlobalBounds()))
        {
          sf::Vector2f push =
            GameObject::push(enemy.getHitbox(), tile.getGlobalBounds());
          enemy.getSprite()->move(0, push.y);
          if (push.y < 0)
          {
            enemy.onGround = true;
          }
          enemy.velocity.y = 0;
          enemy.updateHitBox();
        }
      }
    }

    for (auto& enemy : enemies)
    {
      enemy.updateHealthBar();
      if (GameObject::AABB(player.getAttackHitBox(), enemy.getHitbox()))
      {
        if (
          player.getAttackHitBox().width > 0 && player.is_attcking &&
          enemy.can_damage && enemy.health >= 0)
        {
          sf::Vector2f dir = enemy.getSprite()->getPosition() -
                             player.getSprite()->getPosition();

          std::cout << "Attackimg";
          // normalize
          particleSystem.createParticles(enemy.getSprite()->getPosition());
          float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
          if (len != 0)
          {
            dir /= len;
          }

          shakeDirection = dir;
          enemy.getSprite()->move(dir.x * 40.f, dir.y * 40.f); // knockback
          // trigger shake
          if (canHitStopTimer >= canHitStopCooldown)
          {
            hitStopActive   = true;
            canHitStopTimer = 0.f;
            isShaking       = true;
            shakeTimer      = 0.f;
          }

          enemy.takeDamage(player.damage);
          noise_strength   = 20;
          enemy.can_damage = false;
          sound.setBuffer(hit);

          sound.play();
          damageNumbers.emplace_back(
            player.damage, enemy.getSprite()->getPosition(), font);
        }
      }

      if (GameObject::AABB(player.getHitbox(), enemy.getAttackBox()))
      {
        if (enemy.getAttackBox().width > 0 && enemy.is_attcking && player.can_damage)
        {
          sf::Vector2f dir = enemy.getSprite()->getPosition() -
                             player.getSprite()->getPosition();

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
    }

    t           = clock.getElapsedTime().asSeconds();
    sf::Uint8 r = static_cast<sf::Uint8>(std::sin(t * 3.0f) * 127 + 128);
    sf::Uint8 g = static_cast<sf::Uint8>(std::sin(t * 3.0f + 2) * 127 + 128);
    sf::Uint8 b = static_cast<sf::Uint8>(std::sin(t * 3.0f + 4) * 127 + 128);
    for (auto& dmg : damageNumbers)
    {
      dmg.text.setFillColor(sf::Color(200, r, b));
    }

    particleSystem.update(dt);
    particleSystem.healParticleUpdate(dt, player.getSprite()->getPosition());
    camera.setCenter(player.getSprite()->getPosition());
    window.setView(camera);
    player.playerUpdate(dt);
    for (auto& enemy : enemies)
    {
      enemy.update(dt, player);
    }

    player.updateHealthBar();

    for (auto& dmg : damageNumbers)
    {
      dmg.update(dt);
    }
    for (auto& c : coins)
    {
      c.anim();
      if (
        AABB(*player.getSprite(), *c.getSprite()) and
        c.getSprite()->getColor().a > 0)
      {
        c.getSprite()->setColor(sf::Color(0, 0, 0, 0));
        player.score += 10;
      }
    }
    damageNumbers.erase(
      std::remove_if(
        damageNumbers.begin(),
        damageNumbers.end(),
        [](const DamageNumber& d) { return !d.isAlive(); }),
      damageNumbers.end());
  }
}

bool Level1::allEnemiesDead()
{
  int count = 0;
  for (auto& enemy : enemies)
  {
    if (enemy.is_dead)
    {
      count++;
    }
  }
  if (count >= 6)
  {
    return true;  
  }
  return false;
}

