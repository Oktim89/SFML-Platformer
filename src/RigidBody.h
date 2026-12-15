#pragma once
#ifndef PLATFORMER_RIGIDBODY_H
#  define PLATFORMER_RIGIDBODY_H
#include "GameObject.h"
class RigidBody : public GameObject
{
 public:
  RigidBody();
  ~RigidBody();
 
  void applyForce(const sf::Vector2f& force);
  sf::Vector2f getVelocity() const;
  void rb_update(float dt);


  float mass = 1.0f;
  float gravity_scale = 1.0f;
  sf::Vector2f velocity;
  sf::Vector2f acceleration;
  bool onGround = false;
 private:
  


  const float gravity       = 9.81f;
};
#endif // PLATFORMER_RIGIDBODY_H
