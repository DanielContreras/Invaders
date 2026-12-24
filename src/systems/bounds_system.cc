#include "systems/bounds_system.h"

#include <algorithm>

#include "components/bounds.h"
#include "components/transform.h"
#include "core/coordinator.h"

namespace invaders {

void BoundsSystem::update(Coordinator& coordinator) const {
  for (const Entity entity : entities_) {
    const auto& bounds = coordinator.get_component<Bounds>(entity);
    auto& transform = coordinator.get_component<Transform>(entity);

    transform.position.x = std::clamp(transform.position.x, bounds.min_x, bounds.max_x);
  }
}

} // namespace invaders
