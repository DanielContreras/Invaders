#ifndef LIFETIME_SYSTEM_H_
#define LIFETIME_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;

// Counts down every Lifetime, and destroys the entities whose time is up
class LifetimeSystem : public System {
public:
  // dt is the time since the last frame, in seconds
  void update(Coordinator& coordinator, float dt) const;
};

} // namespace invaders

#endif // LIFETIME_SYSTEM_H_
