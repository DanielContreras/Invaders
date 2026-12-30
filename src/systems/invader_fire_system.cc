#include "systems/invader_fire_system.h"

#include <cstddef>
#include <map>

#include "components/invader.h"
#include "components/transform.h"
#include "core/coordinator.h"

namespace invaders {

std::optional<Entity> InvaderFireSystem::update(Coordinator& coordinator, float dt) {
  elapsed_ += dt;
  if (elapsed_ < interval || entities_.empty()) {
    return std::nullopt;
  }
  elapsed_ = 0.0f;

  const std::vector<Entity> shooters = lowest_invaders(coordinator);
  // Both ends are included, so the last one is size - 1
  std::uniform_int_distribution<std::size_t> pick(0, shooters.size() - 1);
  return shooters[pick(random_)];
}

void InvaderFireSystem::reset() { elapsed_ = 0.0f; }

std::vector<Entity> InvaderFireSystem::lowest_invaders(Coordinator& coordinator) const {
  // From a column to its lowest invader so far
  std::map<int, Entity> lowest;
  for (const Entity entity : entities_) {
    const int column = coordinator.get_component<Invader>(entity).column;
    const float y = coordinator.get_component<Transform>(entity).position.y;

    // try_emplace only adds the entity if its column isn't in the map yet
    const auto [it, added] = lowest.try_emplace(column, entity);
    // y grows downwards, so the lowest invader has the largest y
    if (!added && y > coordinator.get_component<Transform>(it->second).position.y) {
      it->second = entity;
    }
  }

  std::vector<Entity> invaders;
  invaders.reserve(lowest.size());
  for (const auto& [column, entity] : lowest) {
    invaders.push_back(entity);
  }
  return invaders;
}

} // namespace invaders
