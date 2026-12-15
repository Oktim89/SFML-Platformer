#include "RigidBody.h"

RigidBody::RigidBody() {}

RigidBody::~RigidBody() {}


void RigidBody::applyForce(const sf::Vector2f& force) 

{
  velocity += force;


}


sf::Vector2f RigidBody::getVelocity() const
{
  return velocity;
}


void RigidBody::rb_update(float dt)
{
  // Apply gravity
  
    acceleration.y = gravity * gravity_scale * mass;
    velocity += acceleration * dt;
  
  
  acceleration = {0.f, 0.f};
}


