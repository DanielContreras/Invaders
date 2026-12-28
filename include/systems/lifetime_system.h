#ifndef LIFETIME_SYSTEM_H_
#define LIFETIME_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;

/// Destroys the entities whose Lifetime is up.
class LifetimeSystem : public System {
public:
  /// Counts down every Lifetime, and destroys the entities that have none left.
  ///
  /// @param coordinator Holds the entities' components.
  /// @param dt The time since the last update, in seconds.
  void update(Coordinator& coordinator, float dt) const;
};

} // namespace invaders

#endif // LIFETIME_SYSTEM_H_
