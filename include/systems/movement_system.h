#ifndef MOVEMENT_SYSTEM_H_
#define MOVEMENT_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;

// Moves every entity that has a Transform and a RigidBody
class MovementSystem : public System {
public:
  // dt is the time since the last frame, in seconds
  void update(Coordinator& coordinator, float dt) const;
};

} // namespace invaders

#endif // MOVEMENT_SYSTEM_H_
