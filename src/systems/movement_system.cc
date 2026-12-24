#include "systems/movement_system.h"

#include "components/rigid_body.h"
#include "components/transform.h"
#include "core/coordinator.h"

namespace invaders {

void MovementSystem::update(Coordinator& coordinator, float dt) const {
  for (const Entity entity : entities_) {
    auto& transform = coordinator.get_component<Transform>(entity);
    auto& body = coordinator.get_component<RigidBody>(entity);

    // Velocity is in pixels per second, so multiplying by dt gives how far to move this frame.
    // Updating velocity first, then position with the new velocity, keeps things stable when
    // there's acceleration
    body.velocity += body.acceleration * dt;
    transform.position += body.velocity * dt;
  }
}

} // namespace invaders
