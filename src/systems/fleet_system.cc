#include "systems/fleet_system.h"

#include <algorithm>

#include "components/animation.h"
#include "components/renderable.h"
#include "components/transform.h"
#include "core/coordinator.h"

namespace invaders {

void FleetSystem::update(Coordinator& coordinator, float dt) {
  if (entities_.empty()) {
    return;
  }

  elapsed_ += dt;
  // A long frame can be worth more than one step
  while (elapsed_ >= step_interval()) {
    elapsed_ -= step_interval();
    step(coordinator);
  }
}

void FleetSystem::reset() {
  direction_ = 1.0f;
  elapsed_ = 0.0f;
}

float FleetSystem::step_interval() const {
  // The original game moved one invader per frame at 60 fps, so a step of the whole fleet took
  // as many frames as there were invaders
  return static_cast<float>(entities_.size()) / 60.0f;
}

bool FleetSystem::reached(Coordinator& coordinator, float y) const {
  return std::ranges::any_of(entities_, [&](Entity entity) {
    const auto& transform = coordinator.get_component<Transform>(entity);
    const auto& renderable = coordinator.get_component<Renderable>(entity);

    // y grows downwards, so below means larger
    return transform.position.y + renderable.source.h * transform.scale.y > y;
  });
}

void FleetSystem::step(Coordinator& coordinator) {
  const float dx = direction_ * step_size;

  // One invader at the edge is enough to turn the whole fleet around
  const bool at_edge = std::ranges::any_of(entities_, [&](Entity entity) {
    const auto& transform = coordinator.get_component<Transform>(entity);
    const auto& renderable = coordinator.get_component<Renderable>(entity);

    const float left = transform.position.x + dx;
    const float right = left + renderable.source.w * transform.scale.x;
    return left < 0 || right > utils::width;
  });

  for (const Entity entity : entities_) {
    auto& transform = coordinator.get_component<Transform>(entity);
    if (at_edge) {
      transform.position.y += drop_size;
    } else {
      transform.position.x += dx;
    }

    next_frame(coordinator.get_component<Animation>(entity),
               coordinator.get_component<Renderable>(entity));
  }

  if (at_edge) {
    direction_ = -direction_;
  }
}

} // namespace invaders
