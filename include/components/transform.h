#ifndef TRANSFORM_H_
#define TRANSFORM_H_

#include "math/vec2.h"

namespace invaders {

/// Where an entity is on screen, and how big it is drawn.
struct Transform {
  Vec2 position;             ///< Its top-left corner, in window pixels. y grows downwards.
  float rotation = 0.0f;     ///< Not used yet: RenderSystem draws everything upright.
  Vec2 scale = {1.0f, 1.0f}; ///< Its size on screen, as a multiple of its sprite's size.
};

} // namespace invaders

#endif // TRANSFORM_H_
