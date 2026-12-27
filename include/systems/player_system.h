#ifndef PLAYER_SYSTEM_H_
#define PLAYER_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;
struct InputState;

/// Steers every entity that has a Player and a RigidBody.
class PlayerSystem : public System {
public:
  /// Turns the keys that are held into a velocity.
  ///
  /// MovementSystem does the moving, so run this one first.
  ///
  /// @param coordinator Holds the entities' components.
  /// @param input What the player is holding down. Left and right together cancel out.
  void update(Coordinator& coordinator, const InputState& input) const;
};

} // namespace invaders

#endif // PLAYER_SYSTEM_H_
