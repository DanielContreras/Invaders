#ifndef PLAYER_SYSTEM_H_
#define PLAYER_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;
struct InputState;

// Steers every entity that has a Player and a RigidBody
class PlayerSystem : public System {
public:
  // Only sets the velocity: MovementSystem does the moving, so run this one first
  void update(Coordinator& coordinator, const InputState& input) const;
};

} // namespace invaders

#endif // PLAYER_SYSTEM_H_
