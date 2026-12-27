#ifndef COLLIDER_H_
#define COLLIDER_H_

#include "math/rect.h"

namespace invaders {

/// Lets an entity collide with others, using a box on its sprite.
///
/// The box is in the sprite's own pixels: {0, 0} is the sprite's top-left corner, and the entity's
/// scale isn't applied yet.
struct Collider {
  Rect box; ///< The part of the sprite that can be hit, in sprite pixels.
};

} // namespace invaders

#endif // COLLIDER_H_
