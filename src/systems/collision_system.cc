#include "systems/collision_system.h"

#include <cstddef>

#include "components/collider.h"
#include "components/transform.h"
#include "core/coordinator.h"
#include "math/rect.h"

namespace invaders {

namespace {

struct EntityBox {
  Entity entity;
  Rect box;
};

// Where the collider is on screen
Rect screen_box(const Collider& collider, const Transform& transform) {
  return {transform.position.x + collider.box.x * transform.scale.x,
          transform.position.y + collider.box.y * transform.scale.y,
          collider.box.width * transform.scale.x, collider.box.height * transform.scale.y};
}

} // namespace

std::vector<Collision> CollisionSystem::find_collisions(Coordinator& coordinator) const {
  // Work out each box once, instead of once per pair
  std::vector<EntityBox> boxes;
  boxes.reserve(entities_.size());
  for (const Entity entity : entities_) {
    boxes.push_back({entity, screen_box(coordinator.get_component<Collider>(entity),
                                        coordinator.get_component<Transform>(entity))});
  }

  std::vector<Collision> collisions;
  for (std::size_t i = 0; i < boxes.size(); ++i) {
    // Starting after i skips comparing an entity with itself, and seeing each pair twice
    for (std::size_t j = i + 1; j < boxes.size(); ++j) {
      if (overlaps(boxes[i].box, boxes[j].box)) {
        collisions.push_back({boxes[i].entity, boxes[j].entity});
      }
    }
  }
  return collisions;
}

} // namespace invaders
