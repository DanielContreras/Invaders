#ifndef COLLISION_SYSTEM_H_
#define COLLISION_SYSTEM_H_

#include <vector>

#include "core/system.h"

namespace invaders {

class Coordinator;

// Two entities whose colliders overlap
struct Collision {
  Entity first;
  Entity second;
};

// Finds which entities with a Collider and a Transform overlap
class CollisionSystem : public System {
public:
  // Every overlapping pair, once each. It only reports them: what a hit means is up to the caller
  std::vector<Collision> find_collisions(Coordinator& coordinator) const;
};

} // namespace invaders

#endif // COLLISION_SYSTEM_H_
