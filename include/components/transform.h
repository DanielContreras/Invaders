#ifndef TRANSFORM_H_
#define TRANSFORM_H_

#include "math/vec2.h"

namespace invaders {

struct Transform {
  Vec2 position;
  float rotation = 0.0f;
  Vec2 scale = {1.0f, 1.0f};
};

} // namespace invaders

#endif // TRANSFORM_H_
