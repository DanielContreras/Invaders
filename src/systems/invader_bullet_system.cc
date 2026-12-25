#include "systems/invader_bullet_system.h"

#include <set>

#include "core/coordinator.h"

namespace invaders {

void InvaderBulletSystem::destroy_all(Coordinator& coordinator) const {
  // A copy, because destroying an entity removes it from entities_
  const std::set<Entity> bullets = entities_;
  for (const Entity bullet : bullets) {
    coordinator.destroy_entity(bullet);
  }
}

} // namespace invaders
