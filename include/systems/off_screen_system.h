#ifndef OFF_SCREEN_SYSTEM_H_
#define OFF_SCREEN_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;

// Destroys every entity with a DestroyOffScreen, a Transform and a Renderable once no part of it
// is on screen
class OffScreenSystem : public System {
public:
  // Checks positions after they change, so run this one after MovementSystem
  void update(Coordinator& coordinator) const;
};

} // namespace invaders

#endif // OFF_SCREEN_SYSTEM_H_
