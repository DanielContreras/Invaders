#ifndef RIGID_BODY_H_
#define RIGID_BODY_H_

#include "math/vec2.h"

namespace invaders {

// Velocity in pixels per second, acceleration in pixels per second squared
struct RigidBody {
  Vec2 velocity{};
  Vec2 acceleration{};
};

} // namespace invaders

#endif // RIGID_BODY_H_
