#include <optional>
#include <set>
#include <vector>

#include <catch2/catch_test_macros.hpp>

#include "components/invader.h"
#include "components/transform.h"
#include "core/coordinator.h"
#include "systems/invader_fire_system.h"

using namespace invaders;

namespace {

constexpr float interval = InvaderFireSystem::interval;

// A coordinator with the components and the system registered, like Game::init does
struct InvaderFireWorld {
  Coordinator coordinator;
  InvaderFireSystem* system = nullptr;

  InvaderFireWorld() {
    coordinator.register_component<Invader>();
    coordinator.register_component<Transform>();
    system = &coordinator.register_system<InvaderFireSystem>(
      coordinator.make_signature<Invader, Transform>());
  }

  Entity add_invader(int column, float y) {
    const Entity entity = coordinator.create_entity();
    coordinator.add_component(entity, Invader{.column = column});
    coordinator.add_component(entity, Transform{.position = {column * 10.0f, y}});
    return entity;
  }
};

} // namespace

TEST_CASE("Only the lowest invader of each column can shoot", "[invader_fire]") {
  InvaderFireWorld world;
  const Entity top = world.add_invader(0, 100);
  const Entity bottom = world.add_invader(0, 200);
  // Added from the bottom up this time, because the order shouldn't matter
  const Entity other_bottom = world.add_invader(1, 200);
  world.add_invader(1, 100);

  REQUIRE(world.system->lowest_invaders(world.coordinator) == std::vector{bottom, other_bottom});

  SECTION("the next one up takes over when it's destroyed") {
    world.coordinator.destroy_entity(bottom);
    REQUIRE(world.system->lowest_invaders(world.coordinator) == std::vector{top, other_bottom});
  }
}

TEST_CASE("Invaders wait between shots", "[invader_fire]") {
  InvaderFireWorld world;
  const Entity invader = world.add_invader(0, 100);

  // Twice, to check that the wait starts over after a shot
  for (int shot = 0; shot < 2; ++shot) {
    REQUIRE(world.system->update(world.coordinator, interval / 2) == std::nullopt);
    REQUIRE(world.system->update(world.coordinator, interval / 2) == invader);
  }
}

TEST_CASE("A new wave doesn't shoot right away", "[invader_fire]") {
  InvaderFireWorld world;
  // The time goes on while there's nobody left to shoot
  REQUIRE(world.system->update(world.coordinator, interval) == std::nullopt);

  world.system->reset();
  const Entity invader = world.add_invader(0, 100);

  REQUIRE(world.system->update(world.coordinator, interval / 2) == std::nullopt);
  REQUIRE(world.system->update(world.coordinator, interval / 2) == invader);
}

TEST_CASE("Every column gets to shoot", "[invader_fire]") {
  InvaderFireWorld world;
  std::set<Entity> lowest;
  for (int column = 0; column < 3; ++column) {
    world.add_invader(column, 100);
    lowest.insert(world.add_invader(column, 200));
  }

  // Random, but the chance of missing a column in 200 shots is practically zero
  std::set<Entity> shooters;
  for (int shot = 0; shot < 200; ++shot) {
    shooters.insert(world.system->update(world.coordinator, interval).value());
  }

  REQUIRE(shooters == lowest);
}

TEST_CASE("Nothing shoots when no invaders are left", "[invader_fire]") {
  InvaderFireWorld world;
  REQUIRE(world.system->update(world.coordinator, interval) == std::nullopt);
}
