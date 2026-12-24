#include "systems/player_system.h"

#include "components/player.h"
#include "components/rigid_body.h"
#include "core/coordinator.h"
#include "game/input.h"

namespace invaders {

void PlayerSystem::update(Coordinator& coordinator, const InputState& input) const {
  // -1 for left, 1 for right, and 0 when neither or both are held
  const float direction = static_cast<float>(input.right) - static_cast<float>(input.left);

  for (const Entity entity : entities_) {
    const auto& player = coordinator.get_component<Player>(entity);
    auto& body = coordinator.get_component<RigidBody>(entity);

    body.velocity.x = direction * player.speed;
  }
}

} // namespace invaders
