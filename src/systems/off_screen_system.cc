#include "systems/off_screen_system.h"

#include <vector>

#include "components/renderable.h"
#include "components/transform.h"
#include "core/coordinator.h"
#include "utils.h"

namespace invaders {

void OffScreenSystem::update(Coordinator& coordinator) const {
  // Destroying an entity removes it from entities_, which would break a loop over entities_. So
  // this loop only collects them, and the next one destroys them
  std::vector<Entity> off_screen;

  for (const Entity entity : entities_) {
    const auto& transform = coordinator.get_component<Transform>(entity);
    const auto& renderable = coordinator.get_component<Renderable>(entity);

    const float left = transform.position.x;
    const float top = transform.position.y;
    const float right = left + renderable.source.w * transform.scale.x;
    const float bottom = top + renderable.source.h * transform.scale.y;

    if (right <= 0 || left >= utils::width || bottom <= 0 || top >= utils::height) {
      off_screen.push_back(entity);
    }
  }

  for (const Entity entity : off_screen) {
    coordinator.destroy_entity(entity);
  }
}

} // namespace invaders
