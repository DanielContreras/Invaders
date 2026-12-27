#ifndef OFF_SCREEN_SYSTEM_H_
#define OFF_SCREEN_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;

/// Destroys entities that have left the screen.
///
/// It works on every entity with a DestroyOffScreen, a Transform and a Renderable.
class OffScreenSystem : public System {
public:
  /// Destroys every entity with no part left on screen.
  ///
  /// It checks positions after they change, so run this one after MovementSystem.
  void update(Coordinator& coordinator) const;
};

} // namespace invaders

#endif // OFF_SCREEN_SYSTEM_H_
