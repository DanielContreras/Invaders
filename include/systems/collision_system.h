#ifndef COLLISION_SYSTEM_H_
#define COLLISION_SYSTEM_H_

#include <vector>

#include "core/system.h"

namespace invaders {

class Coordinator;

/// Two entities whose colliders overlap, in no particular order.
struct Collision {
  Entity first;  ///< One of the two.
  Entity second; ///< The other one.
};

/// Finds which entities with a Collider and a Transform overlap.
class CollisionSystem : public System {
public:
  /// Finds every pair that overlaps.
  ///
  /// It only reports them: what a hit means is up to the caller.
  ///
  /// @param coordinator Holds the entities' components.
  /// @return Each pair once. An entity can be in several pairs.
  std::vector<Collision> find_collisions(Coordinator& coordinator) const;
};

} // namespace invaders

#endif // COLLISION_SYSTEM_H_
