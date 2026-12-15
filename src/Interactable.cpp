#include "Interactable.h"

Interactable::Interactable() {}

Interactable::~Interactable() {}

void Interactable::init() 
{
	

	box.setSize({ 64.f*2, 64.f });
  box.setFillColor(sf::Color(200,200,128));
  box.setOrigin(
    box.getGlobalBounds().width / 2, box.getGlobalBounds().height / 2);
  box.setPosition({ 1080 / 2.f, 720 - 65 *2});


}

void Interactable::render(sf::RenderWindow& window) 
{

	
	//window.draw(box);



}

void Interactable::anim() {
  t       = clock.getElapsedTime().asSeconds();
  float s = std::sin(5 * t);

	getSprite()->move(0, s*2.0f);



}


