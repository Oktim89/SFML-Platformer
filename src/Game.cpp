#include "Game.h"
#include <iostream>


Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  srand(time(NULL));
}

Game::~Game()
{

}

bool Game::init()
{
  font.loadFromFile("../Data/Fonts/OpenSans-Bold.ttf");
  backgroundImage.loadFromFile("../Data/Images/lvl1.png");
  imageEdgeDetection(backgroundImage);
  backgroundTexture.loadFromImage(backgroundImage);
  backgroundSprite.setTexture(backgroundTexture);
  
  negative.loadFromFile("../Data/Shaders/negative.frag", sf::Shader::Fragment);
  flash.loadFromFile("../Data/Shaders/White.frag", sf::Shader::Fragment);
  hg.loadFromFile("../Data/Shaders/hologram.frag", sf::Shader::Fragment);
  
  sf::Shader::bind(&negative);
  sf::Shader::bind(&hg);
  rules.setFont(font);
  rules.setString("Press A and D to move \n J to attack ,K  to heal and L to roll\n Rolling takes stamina so use it carefully \nGo and pick a weapon\n Kill all Enemies in the room to pass\n The yellow door is to the right to continue" );
  rules.setCharacterSize(20);
  rules.setFillColor(sf::Color(255, 255, 0, 255));
  rules.setPosition(
    -420,
    500.f);
  background.setSize(sf::Vector2f(1080, 720));
  background.setPosition(0, 0);
  background.setFillColor(sf::Color(0, 0, 0, 170));

  pause_menu_text.setFont(font);
  pause_menu_title_text.setFont(font);
  pause_menu_title_text.setString("Pause Menu");
  pause_menu_title_text.setPosition(
    (window.getSize().x / 2) -
      pause_menu_title_text.getGlobalBounds().width / 2,
    window.getSize().y / 2);
  pause_menu_text.setString("Press P to Resume");
  pause_menu_text.setPosition(
    (window.getSize().x / 2) - pause_menu_text.getGlobalBounds().width / 2,
    window.getSize().y * 0.3);
  if (!font.loadFromFile("../Data/Fonts/OpenSans-Bold.ttf"))

  {
    std::cout << "Font not found" << std::endl;
  }

  menuTitle.setFont(font);
  menuTitle.setString("BRICK BREAKER");
  menuTitle.setCharacterSize(64);
  menuTitle.setFillColor(sf::Color::White);
  menuTitle.setPosition(window.getSize().x / 2.f - 220.f, 150.f);

  menuPlay.setFont(font);
  menuPlay.setString("Play");
  menuPlay.setCharacterSize(40);
  menuPlay.setPosition(window.getSize().x / 2.f - 50.f, 300.f);

  menuQuit.setFont(font);
  menuQuit.setString("Quit");
  menuQuit.setCharacterSize(40);
  menuQuit.setPosition(window.getSize().x / 2.f - 50.f, 360.f);

  score_text.setFont(font);
  score_text.setString("Score:" + std::to_string(score));
  score_text.setCharacterSize(30);
  score_text.setFillColor(sf::Color(255, 255, 0, 255));
  score_text.setPosition(
    window.getSize().x - score_text.getGlobalBounds().width -
      score_text.getLetterSpacing() - 10.f,
    10.f);

  menuPlay.setFillColor(sf::Color::Yellow);
  menuQuit.setFillColor(sf::Color::White);
  menu_hint_text.setFont(font);
  menu_hint_text.setString("");
  menu_hint_text.setPosition(0, 600);
  menu_hint_text.setCharacterSize(16);
  menu_hint_text.setFillColor(sf::Color(255, 200, 128, 255));
  //Shaders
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
  
  camera = window.getDefaultView();

  player.initSprite(playerTexture, "../Data/2D-Pixel-Art-Character-Template/Idle/Player Idle 48x48.png");
  player.mass = 70;

  
  
  player.init();
  player.getSprite()->move(100.f,300.f);  
  

  level0.init();
  level1.init();
  level2.init();
  level3.init();

  
  background.setFillColor(sf::Color::Blue);
  background.setSize({ 1080.f, 720.f });
  background.setPosition({ 0, 0 });
 

  for (int i = 0; i < numSqaures; i++)
  {
    for (int j = 0; j < numSqaures; j++)
    {
      
      effects[i][j].square.setFillColor(sf::Color(0, 0, 0, 255));
      effects[i][j].maxHeight = effects[i][j].maxHeight / numSqaures;
      effects[i][j].maxWidth  = effects[i][j].maxWidth / numSqaures;
      effects[i][j].visible   = true;
      effects[i][j].square.setSize(
        { effects[i][j].maxWidth, effects[i][j].maxHeight });
      effects[i][j].square.setPosition(
        j * effects[i][j].maxWidth + effects[i][j].maxWidth/2,
        i * effects[i][j].maxHeight + effects[i][j].maxHeight / 2);
      effects[i][j].square.setOrigin(
        effects[i][j].maxWidth / 2, effects[i][j].maxHeight / 2);
      
    }
  }

   interact.init();
  interact
    .initSprite(idleSw,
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
    weaponSelect_1.getSprite()->setTextureRect(
      sf::IntRect(0, 0, 80, 60));
    weaponSelect_1.getSprite()->setScale(3, 3);
    weaponSelect_1.getSprite()->setPosition(weaponSelect_1.box.getPosition());
    weaponSelect_1.getSprite()->move(-150, -95);
  interactText.setString("E");
    interactText.setFont(font);
  interactText.setFillColor(sf::Color::Blue);
  interactText.setCharacterSize(50);
 // interactText.setPosition(500,500);
  eButton.loadFromFile("../Data/Fonts/Keyboard Letters and Symbols.png");
  eButtonSprite.setTexture(eButton);
  eButtonSprite.setTextureRect(sf::IntRect(0, 0, 16, 16));
  eButtonSprite.setScale(3, 3);
  eButtonSprite.setPosition(505, 500);

    eButtonSprite2.setTexture(eButton);
  eButtonSprite2.setTextureRect(sf::IntRect(0, 0, 16, 16));
  eButtonSprite2.setScale(3, 3);
  eButtonSprite2.setPosition(710, 500);


 

  hit.loadFromFile("../Data/Audio/hit.wav");
  hurt.loadFromFile("../Data/Audio/hitHurt.wav");
  sound.setBuffer(hit);
  /*backgroundSprite.setOrigin(
    backgroundSprite.getLocalBounds().width / 2,
    backgroundSprite.getLocalBounds().height / 2 );*/
  return true;
}





void Game::update(float dt) {
  
  switch (state)
  {
    case GameState::Playing:
    {
     
      switch (levels)
      {
        case Game::Levels::Level0:
        {
           
          
          level0.update(dt, player, particleSystem, camera, window);
          if (GameObject::AABB(*player.getSprite(), level0.exit_door.box))
          {
            if (level0.allEnemiesDead())
            {
              player.getSprite()->setPosition(
                level1.start_door.box.getPosition());

              levels = Levels::Level1;
              player.healthPot[0].available = true;
              player.healthPot[1].available = true;
              player.healthPot[2].available = true;
            
            }
            
          }
        }

          break;
        case Game::Levels::Level1:
        {
          level1.update(dt, player, particleSystem, camera, window);

          if (GameObject::AABB(*player.getSprite(), level1.exit_door.box))
          {
            if (level1.allEnemiesDead())
            {
              player.getSprite()->setPosition(
                level2.start_door.box.getPosition());

              levels = Levels::Level2;
              player.healthPot[0].available = true;
              player.healthPot[1].available = true;
              player.healthPot[2].available = true;
            }
          }
        }
          break;
        case Game::Levels::Level2:
        {
          level2.update(dt, player, particleSystem, camera, window);
          if (GameObject::AABB(*player.getSprite(), level2.exit_door.box))
          {
            if (level2.allEnemiesDead())
            {
              player.getSprite()->setPosition(
                level3.start_door.box.getPosition());

              levels = Levels::Level3;
              player.healthPot[0].available = true;
              player.healthPot[1].available = true;
              player.healthPot[2].available = true;
            }
          }

        }
          break;
        case Game::Levels::Level3:
            level3.update(dt, player, particleSystem, camera, window);
          if (level3.allEnemiesDead())
          {
            state = GameState::Victory;
          }
            
          break;
        default:
          break;
      }
      
      
    }
      break;



    case GameState::Menu:
      {
      
      window.setView(window.getDefaultView());
        menuTitle.setString("Not Blasphemous");

        menuPlay.setString("Play");

        menuQuit.setString("Quit");
    
    
    }
        break;
    case GameState::Paused:
    {
        window.setView(window.getDefaultView());
      for (int i = 0; i < numSqaures; i++)
      {
        for (int j = 0; j < numSqaures; j++)
        {
          if (effects[i][j].visible)
          {
            effects[i][j].timer += dt;
            float progress = effects[i][j].timer / effects[i][j].duration;
            float sizeX    = effects[i][j].maxWidth * progress;
            float sizeY    = effects[i][j].maxHeight * progress;
            effects[i][j].square.setSize({ sizeX, sizeY });
              if (progress >= 1.f)
              {
                effects[i][j].visible = false;
                effects[i][j].timer   = 0.f;
                effects[i][j].square.setSize({ 0, 0 });
              }
          }
        }
      }
      
      
      
    }
          
      break; 
      case GameState::Exit:
      {
        window.close();
      }
      break;
      case GameState::Rules:
      {



      }
    default:
      break;
  }
     
 
  
}



void Game::render()
{
 
    switch (state)
  {
    case GameState::Playing:
    {
      
      if (player.is_dead)
      {
        state = GameState::GameOver;
      }
      switch (levels)
      {
        case Levels::Level0:
        {
          
          window.draw(backgroundSprite);
          level0.render(window,player,particleSystem);
          window.draw(rules);
          

          //window.draw(player.debugrect);
        }
        break;
        case Levels::Level1:
        {
          
          window.draw(backgroundSprite);
          level1.render(window,player,particleSystem);
         
           
        }
        break;
        case Levels::Level2:
        {
          window.draw(backgroundSprite);
          level2.render(window, player, particleSystem);
        }
        break;
        case Levels::Level3:
        {
          window.draw(backgroundSprite);
          level3.render(window, player, particleSystem);
        }
        break;
        default:
          break;
      }
      
      player.renderHealthBar(window,camera);
      
      for (auto& dmg : damageNumbers)
      {
        dmg.render(window);
      }
      // window.draw(enemy.debugrect);
      particleSystem.render(window);
     
    }
      break;
    case GameState::Menu:
        window.setView(window.getDefaultView());
      window.draw(menuTitle);
      window.draw(menuPlay);
      window.draw(menuQuit);
      window.draw(menu_hint_text);
      break;
    case GameState::Paused:
      

      window.draw(background);
      /*for (int i = 0; i < numSqaures; i++)
      {
        for (int j = 0; j < numSqaures; j++)
        {
          window.draw(effects[i][j].square);
          
          
        }
      }*/
      window.draw(pause_menu_title_text);
      window.draw(pause_menu_text);
      
      break; 
      case GameState::GameOver:
    {
        window.setView(window.getDefaultView());
        menuTitle.setString("YOU Lose");
        window.draw(menuTitle);
        window.draw(menuPlay);
        window.draw(menuQuit);
        window.draw(menu_hint_text);
    }
    break;
    case GameState::Victory:
    {
      window.setView(window.getDefaultView());
      menuTitle.setString("YOU WIN");
      window.draw(menuTitle);
      window.draw(menuPlay);
      window.draw(menuQuit);
      window.draw(menu_hint_text);
    }
    break;
    default:
      break;
  }

  
}

void Game::mouseClicked(sf::Event event)
{
  //get the click position
  sf::Vector2i click = sf::Mouse::getPosition(window);


}

void Game::keyPressed(sf::Event event)
{
  switch (state)
  {
    case GameState::Playing:
    {
      if (player.canMove)
      {
        if (
          sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
          sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        {
          player.changeLeft(true);
        }

        if (
          sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
          sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        {
          player.changeRight(true);
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::J))
        {
          player.Startattack();
        }
        if (event.key.code == sf::Keyboard::Space || event.key.code == sf::Keyboard::W)
          player.Startjump();

        if (event.key.code == sf::Keyboard::L)
        {
          player.startRoll();
        }
      }
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::K))
      {
        if (player.reducePotion())
        {
          particleSystem.createHealParticles(player.getSprite()->getPosition());
        }
      }
      if (GameObject::AABB(*player.getSprite(), *weaponSelect_1.getSprite()))
      {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
        {
          player.select = 1;
        }
      }

      if (GameObject::AABB(*player.getSprite(), interact.box))
      {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::E))
        {
          player.select = 2;
        }
        
      }
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::P))
      {
        state = GameState::Paused;
      } 
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
      {
        state = GameState::Paused;
      } 
    }
    
      break;
    case GameState::Menu:
    {
      if (
        event.key.code == sf::Keyboard::Up ||
        event.key.code == sf::Keyboard::Down ||
        event.key.code == sf::Keyboard::W || event.key.code == sf::Keyboard::S)
      {
        menuIndex = 1 - menuIndex; // toggle 0 <-> 1

        menuPlay.setFillColor(
          menuIndex == 0 ? sf::Color::Yellow : sf::Color::White);
        menuQuit.setFillColor(
          menuIndex == 1 ? sf::Color::Yellow : sf::Color::White);
      }
      if (event.key.code == sf::Keyboard::Enter)
      {
        if (menuIndex == 0)
          state = GameState::Playing;
        else
          state = GameState::Exit;
      }
    
    
    }
        break;
    case GameState::Paused:
      if (event.key.code == sf::Keyboard::P)
      {
         state = GameState::Playing;
      } 
            if (event.key.code == sf::Keyboard::Escape)
      {
        state = GameState::Menu;
      } 
      break; 

    case GameState::GameOver:
      if (event.key.code == sf::Keyboard::Escape)
      {
        state = GameState::Menu;
        reset();
      }
      if (
        event.key.code == sf::Keyboard::Up ||
        event.key.code == sf::Keyboard::Down ||
        event.key.code == sf::Keyboard::W || event.key.code == sf::Keyboard::S)
      {
        menuIndex = 1 - menuIndex; // toggle 0 <-> 1

        menuPlay.setFillColor(
          menuIndex == 0 ? sf::Color::Yellow : sf::Color::White);
        menuQuit.setFillColor(
          menuIndex == 1 ? sf::Color::Yellow : sf::Color::White);
      }
      if (event.key.code == sf::Keyboard::Enter)
      {
        if (menuIndex == 0)
        {
          reset();
          state = GameState::Menu;
        }
          

        else
          state = GameState::Exit;
      }
      break;
      case GameState::Victory:
      
        {
          if (
            event.key.code == sf::Keyboard::Up ||
            event.key.code == sf::Keyboard::Down ||
            event.key.code == sf::Keyboard::W ||
            event.key.code == sf::Keyboard::S)
          {
            menuIndex = 1 - menuIndex; // toggle 0 <-> 1

            menuPlay.setFillColor(
              menuIndex == 0 ? sf::Color::Yellow : sf::Color::White);
            menuQuit.setFillColor(
              menuIndex == 1 ? sf::Color::Yellow : sf::Color::White);
          }
          if (event.key.code == sf::Keyboard::Enter)
          {
            if (menuIndex == 0)
            {
              reset();
              state = GameState::Menu;
            }
              
            else
              state = GameState::Exit;
          }
    
        
      }
      

      break;
    default:
      break;
  }
  
  

}

void Game::keyReleased(sf::Event event) 
{
  if (event.key.code == sf::Keyboard::A || event.key.code == sf::Keyboard::Left)
  {
    player.changeLeft(false);
    
  }

  if (event.key.code == sf::Keyboard::D || event.key.code == sf::Keyboard::Right)
  {
    player.changeRight(false);
    
  }




}




void Game::imageEdgeDetection(sf::Image& image)
{

  sf::Image src       = image;
  sf::Vector2u size   = src.getSize();
  unsigned int width  = size.x;
  unsigned int height = size.y;

  sf::Image dst;
  dst.create(width, height, sf::Color::Black);

  const sf::Uint8* pixels = src.getPixelsPtr();

  
  int Gx[3][3] = { { -1, 0, 1 }, { -2, 0, 2 }, { -1, 0, 1 } };
  int Gy[3][3] = { { -1, -2, -1 }, { 0, 0, 0 }, { 1, 2, 1 } };

  for (unsigned int y = 0; y < height; ++y)
  {
    for (unsigned int x = 0; x < width; ++x)
    {
     
      int sumRx = 0, sumGx = 0, sumBx = 0;
      int sumRy = 0, sumGy = 0, sumBy = 0;

      for (int i = 0; i < 3; ++i)
      {
        for (int j = 0; j < 3; ++j)
        {
          int neighborX = std::clamp(
            static_cast<int>(x) + i - 1, 0, static_cast<int>(width) - 1);
          int neighborY = std::clamp(
            static_cast<int>(y) + j - 1, 0, static_cast<int>(height) - 1);
          unsigned int neighborIndex = (neighborY * width + neighborX) * 4;

          int pr = pixels[neighborIndex + 0];
          int pg = pixels[neighborIndex + 1];
          int pb = pixels[neighborIndex + 2];

          int kx = Gx[i][j];
          int ky = Gy[i][j];

          sumRx += pr * kx;
          sumGx += pg * kx;
          sumBx += pb * kx;

          sumRy += pr * ky;
          sumGy += pg * ky;
          sumBy += pb * ky;
        }
      }

      auto mag = [](int a, int b) -> sf::Uint8
      {
        // compute sqrt(a^2 + b^2) 
        float v = std::sqrt(
          static_cast<float>(a) * static_cast<float>(a) +
          static_cast<float>(b) * static_cast<float>(b));
        int iv = static_cast<int>(std::round(v));
        if (iv < 20)
          iv = 0;
        if (iv > 255)
          iv = 255;
        return static_cast<sf::Uint8>(iv);
      };

      sf::Uint8 r = mag(sumRx, sumRy);
      sf::Uint8 g = mag(sumGx, sumGy);
      sf::Uint8 b = mag(sumBx, sumBy);

      dst.setPixel(x, y, sf::Color(r, g, b));
    }
  }

 
  image = dst;
}

void Game::reset() {


    levels = Levels::Level0;

    level0.init();
  level1.init();
    level2.init();
  level3.init();
    player.is_dead = false;
  player.health  = player.maxHealth;
    player.getSprite()->setPosition(100.f, 300.f);
    
  player.animPlayer.time_between_frames = 0.08f;
    player.healthPot[0].available         = true;
    player.healthPot[1].available         = true;
    player.healthPot[2].available         = true;
  
}
  /*Where I learned shaders: https://thebookofshaders.com/ */