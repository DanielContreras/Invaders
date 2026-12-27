#ifndef ENTITY_MANAGER_H_
#define ENTITY_MANAGER_H_

#include <array>
#include <cassert>
#include <queue>

#include "types.h"

namespace invaders {

/// Hands out entity numbers, and remembers which components each entity has.
class EntityManager {
public:
  /// Makes every number from 0 to max_entities - 1 available.
  EntityManager() {
    for (Entity entity = 0; entity < max_entities; ++entity) {
      available_entities_.push(entity);
    }
  }

  /// Creates an entity.
  ///
  /// @pre There are fewer than max_entities entities.
  /// @return The number that has been free the longest.
  Entity create_entity() {
    assert(living_entity_count < max_entities && "Too many entities in existence");

    Entity id = available_entities_.front();
    available_entities_.pop();
    ++living_entity_count;

    return id;
  }

  /// Clears the entity's signature, and frees its number to be used again.
  void destroy_entity(Entity entity) {
    assert(entity < max_entities && "Entity out of range");

    signatures_[entity].reset();
    available_entities_.push(entity);
    --living_entity_count;
  }

  /// Replaces the record of which components an entity has.
  void set_signature(Entity entity, Signature signature) {
    assert(entity < max_entities && "Entity out of range");

    signatures_[entity] = signature;
  }

  /// Finds which components an entity has. A destroyed entity has none.
  Signature get_signature(Entity entity) const {
    assert(entity < max_entities && "Entity out of range");

    return signatures_[entity];
  }

private:
  std::queue<Entity> available_entities_{};
  std::array<Signature, max_entities> signatures_{};
  uint32_t living_entity_count{};
};

} // namespace invaders

#endif // ENTITY_MANAGER_H_
