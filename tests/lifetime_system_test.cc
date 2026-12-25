#include <set>

#include <catch2/catch_test_macros.hpp>

#include "components/lifetime.h"
#include "core/coordinator.h"
#include "systems/lifetime_system.h"

using namespace invaders;

namespace {

// A coordinator with the component and the system registered, like Game::init does
struct LifetimeWorld {
  Coordinator coordinator;
  LifetimeSystem* system = nullptr;

  LifetimeWorld() {
    coordinator.register_component<Lifetime>();
    system = &coordinator.register_system<LifetimeSystem>(coordinator.make_signature<Lifetime>());
  }

  Entity add(float seconds) {
    const Entity entity = coordinator.create_entity();
    coordinator.add_component(entity, Lifetime{seconds});
    return entity;
  }
};

} // namespace

TEST_CASE("An entity is destroyed when its time is up", "[lifetime]") {
  LifetimeWorld world;
  world.add(1.0f);

  world.system->update(world.coordinator, 0.75f);
  REQUIRE(world.system->entities_.size() == 1);

  world.system->update(world.coordinator, 0.25f);
  REQUIRE(world.system->entities_.empty());
}

TEST_CASE("Each entity has its own time", "[lifetime]") {
  LifetimeWorld world;
  world.add(0.5f);
  const Entity longest = world.add(2.0f);
  world.add(0.5f);

  world.system->update(world.coordinator, 1.0f);

  REQUIRE(world.system->entities_ == std::set{longest});
}
