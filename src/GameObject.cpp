#include "GameObject.h"



GameObject::GameObject()
{
  sprite = new sf::Sprite;
}

GameObject::~GameObject()
{
  delete sprite;
  
}

bool GameObject::initSprite(sf::Texture& texture, std::string filename)
{
  if (!texture.loadFromFile(filename))
  {
    std::cout << "Failed to load texture from file: " << filename << std::endl;
    return false;
  }

  sprite->setTexture(texture);

  return true;
}

bool GameObject::initSpriteTex(sf::Texture& texture)
{


  sprite->setTexture(texture);

  return true;
}

sf::Sprite* GameObject::getSprite()
{
  return sprite;
}
bool GameObject::AABB(const sf::FloatRect sprite1, const sf::FloatRect sprite2)
{
  sf::FloatRect box1 = sprite1;
  sf::FloatRect box2 = sprite2;

  return (
    box1.left < box2.left + box2.width && box1.left + box1.width > box2.left &&
    box1.top < box2.top + box2.height && box1.top + box1.height > box2.top);
}

bool GameObject::AABB(GameObject& g1, GameObject& g2)
{
  sf::FloatRect box1 = g1.getSprite()->getGlobalBounds();
  sf::FloatRect box2 = g2.getSprite()->getGlobalBounds();
  return (
    box1.left < box2.left + box2.width && box1.left + box1.width > box2.left &&
    box1.top < box2.top + box2.height && box1.top + box1.height > box2.top);
}

bool GameObject::AABB(sf::Sprite& sprite1, sf::Sprite& sprite2)
{
  sf::FloatRect box1 = sprite1.getGlobalBounds();
  sf::FloatRect box2 = sprite2.getGlobalBounds();

  return (
    box1.left < box2.left + box2.width && box1.left + box1.width > box2.left &&
    box1.top < box2.top + box2.height && box1.top + box1.height > box2.top);
}


bool GameObject::AABB(sf::Sprite& sprite1, sf::RectangleShape& sprite2)
{
  sf::FloatRect box1 = sprite1.getGlobalBounds();
  sf::FloatRect box2 = sprite2.getGlobalBounds();

  return (
    box1.left < box2.left + box2.width && box1.left + box1.width > box2.left &&
    box1.top < box2.top + box2.height && box1.top + box1.height > box2.top);
}
sf::Vector2f GameObject::rotateVec(sf::Vector2f& newNormal, float deg)
{
  float r = deg * 3.14159265f / 180.f;

  float c = std::cos(r);
  float s = std::sin(r);

  return { newNormal.x * c - newNormal.y * s,
           newNormal.x * s + newNormal.y * c };
}

char GameObject::overlap(const sf::FloatRect& a, const sf::FloatRect& b)
{
  if (!a.intersects(b))
    return 'n';

  float aLeft   = a.left;
  float aRight  = a.left + a.width;
  float aTop    = a.top;
  float aBottom = a.top + a.height;

  float bLeft   = b.left;
  float bRight  = b.left + b.width;
  float bTop    = b.top;
  float bBottom = b.top + b.height;

  float overlapLeft   = aRight - bLeft;
  float overlapRight  = bRight - aLeft;
  float overlapTop    = aBottom - bTop;
  float overlapBottom = bBottom - aTop;

  float minX = std::min(overlapLeft, overlapRight);
  float minY = std::min(overlapTop, overlapBottom);

  
  if (minX < minY)
  {
    // Horizontal collision
    return (overlapLeft < overlapRight) ? 'l' : 'r';
  }
  else
  {
    // Vertical collision
    return (overlapTop < overlapBottom) ? 't' : 'b';
  }
}

sf::Vector2f GameObject::push(const sf::FloatRect& a, const sf::FloatRect& b)
{
  if (!a.intersects(b))
    return { 0.f, 0.f };

  float aLeft   = a.left;
  float aRight  = a.left + a.width;
  float aTop    = a.top;
  float aBottom = a.top + a.height;

  float bLeft   = b.left;
  float bRight  = b.left + b.width;
  float bTop    = b.top;
  float bBottom = b.top + b.height;

  float overlapLeft   = aRight - bLeft;
  float overlapRight  = bRight - aLeft;
  float overlapTop    = aBottom - bTop;
  float overlapBottom = bBottom - aTop;

  // Find smallest overlap per axis 
  float minX = std::min(overlapLeft, overlapRight);
  float minY = std::min(overlapTop, overlapBottom);

  sf::Vector2f push(0.f, 0.f);

  
  if (minX < minY)
  {
    // Horizontal resolution
    if (overlapLeft < overlapRight)
      push.x = -overlapLeft;
    else
      push.x = overlapRight;
  }
  else
  {
    // Vertical resolution
    if (overlapTop < overlapBottom)
      push.y = -overlapTop;
    else
      push.y = overlapBottom;
  }

  return push;
}

bool GameObject::SAT(sf::Sprite& sprite1, sf::Sprite& sprite2)
{
  return false;
}

float GameObject::radToDeg(float rad)
{
  return rad * 180.f / 3.14159265f;
}

float GameObject::degToRad(float deg)
{
  return deg * 3.14159265f / 180.f;
}


float GameObject::lerp(float v1, float v2, float t)
{
  return v1 + t * (v2 - v1);
}
void GameObject::fitTextToBox(sf::Text& text, float boxW, float boxH, const sf::Vector2f& cellPos)
{
  sf::FloatRect bounds = text.getLocalBounds();
  if (bounds.width <= 0.f || bounds.height <= 0.f)
  {
    // fallback: place at top-left of the cell
    text.setPosition(cellPos);
    return;
  }

  // compute scale to fit (do not upscale)
  float scaleX = boxW / bounds.width;
  float scaleY = boxH / bounds.height;
  float scale  = std::min(scaleX, scaleY);
  if (scale > 1.f)
    scale = 1.f;

  text.setScale(scale, scale);

  // scaled width/height
  float sw = bounds.width * scale;
  float sh = bounds.height * scale;

  // center inside the cell
  float x = cellPos.x + (boxW - sw) * 0.5f;
  float y = cellPos.y + (boxH - sh) * 0.5f;

  // local bounds can have a non-zero left/top; compensate for that
  text.setPosition(x - bounds.left * scale, y - bounds.top * scale);
}



float GameObject::PerlinNoise1D(float x)
{ // grid points around x
  int left  = static_cast<int>(std::floor(x));
  int right = left + 1;

  float d1 = x - left;
  float d2 = x - right; // finding the distance

  float grad1 = gradient(left);  // -1 or +1
  float grad2 = gradient(right); // -1 or +1

  float v1 = grad1 * d1;
  float v2 = grad2 * d2;
  float t  = fade(d1);

  return lerp(v1, v2, t);
}
float GameObject::gradient(int x)
{
  int h = hash1D(x);
  return (h & 1) == 0 ? 1.0f : -1.0f;
}
int GameObject::hash1D(int x)
{
  x = (x ^ 61) ^ (x >> 16);
  x *= 9;
  x = x ^ (x >> 4);
  x *= 0x27d4eb2d;
  x = x ^ (x >> 15);
  return x;
}

float GameObject::fade(float t)
{
  return t * t * t * (t * (t * 6 - 15) + 10);
}
