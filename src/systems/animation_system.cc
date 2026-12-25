#include "systems/animation_system.h"

#include "components/animation.h"
#include "components/frame_timer.h"
#include "components/renderable.h"
#include "core/coordinator.h"

namespace invaders {

void AnimationSystem::update(Coordinator& coordinator, float dt) const {
  for (const Entity entity : entities_) {
    auto& timer = coordinator.get_component<FrameTimer>(entity);
    timer.elapsed += dt;

    // A long frame of the game can be worth more than one frame of the animation
    while (timer.elapsed >= timer.seconds_per_frame) {
      timer.elapsed -= timer.seconds_per_frame;
      next_frame(coordinator.get_component<Animation>(entity),
                 coordinator.get_component<Renderable>(entity));
    }
  }
}

} // namespace invaders
