#ifndef COLLIDER_H_
#define COLLIDER_H_

#include "math/rect.h"

namespace invaders {

// Lets an entity collide with others
struct Collider {
  // The part of the sprite that can be hit, in the sprite's own pixels: {0, 0} is its top-left
  // corner, and the entity's scale isn't applied yet
  Rect box;
};

} // namespace invaders

#endif // COLLIDER_H_
