#ifndef PLAYER_BULLET_SYSTEM_H_
#define PLAYER_BULLET_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;

/// Keeps track of the player's bullets: entities with a PlayerBullet, a Transform and a Renderable.
class PlayerBulletSystem : public System {
public:
  /// Whether any part of a bullet is still below the top edge of the screen.
  ///
  /// The player can't fire again while there is one.
  bool any_on_screen(Coordinator& coordinator) const;
};

} // namespace invaders

#endif // PLAYER_BULLET_SYSTEM_H_
