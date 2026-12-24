#include "systems/player_bullet_system.h"

#include <algorithm>

#include "components/renderable.h"
#include "components/transform.h"
#include "core/coordinator.h"

namespace invaders {

bool PlayerBulletSystem::any_on_screen(Coordinator& coordinator) const {
  return std::any_of(entities_.begin(), entities_.end(), [&coordinator](Entity entity) {
    const auto& transform = coordinator.get_component<Transform>(entity);
    const auto& renderable = coordinator.get_component<Renderable>(entity);

    // y grows downwards, and the top edge of the screen is 0
    const float bottom = transform.position.y + renderable.source.h * transform.scale.y;
    return bottom > 0;
  });
}

} // namespace invaders
