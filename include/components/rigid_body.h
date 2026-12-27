#ifndef RIGID_BODY_H_
#define RIGID_BODY_H_

#include "math/vec2.h"

namespace invaders {

/// How an entity moves. MovementSystem applies it to the entity's Transform.
struct RigidBody {
  Vec2 velocity{};     ///< In window pixels per second.
  Vec2 acceleration{}; ///< In window pixels per second squared.
};

} // namespace invaders

#endif // RIGID_BODY_H_
