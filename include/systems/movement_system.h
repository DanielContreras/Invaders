#ifndef MOVEMENT_SYSTEM_H_
#define MOVEMENT_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;

/// Moves every entity that has a Transform and a RigidBody.
class MovementSystem : public System {
public:
  /// Applies the acceleration to the velocity, and then the velocity to the position.
  ///
  /// @param coordinator Holds the entities' components.
  /// @param dt The time since the last update, in seconds.
  void update(Coordinator& coordinator, float dt) const;
};

} // namespace invaders

#endif // MOVEMENT_SYSTEM_H_
