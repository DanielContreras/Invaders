#include "systems/lifetime_system.h"

#include <vector>

#include "components/lifetime.h"
#include "core/coordinator.h"

namespace invaders {

void LifetimeSystem::update(Coordinator& coordinator, float dt) const {
  // Collect first, destroy after: destroying an entity changes entities_
  std::vector<Entity> expired;

  for (const Entity entity : entities_) {
    auto& lifetime = coordinator.get_component<Lifetime>(entity);
    lifetime.seconds_left -= dt;
    if (lifetime.seconds_left <= 0) {
      expired.push_back(entity);
    }
  }

  for (const Entity entity : expired) {
    coordinator.destroy_entity(entity);
  }
}

} // namespace invaders
