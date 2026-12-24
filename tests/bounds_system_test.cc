#include <catch2/catch_test_macros.hpp>

#include "components/bounds.h"
#include "components/transform.h"
#include "core/coordinator.h"
#include "printers.h"
#include "systems/bounds_system.h"

using namespace invaders;

namespace {

// A coordinator with the components and the system registered, like Game::init does
struct BoundsWorld {
  Coordinator coordinator;
  BoundsSystem* bounds = nullptr;

  BoundsWorld() {
    coordinator.register_component<Bounds>();
    coordinator.register_component<Transform>();
    bounds =
      &coordinator.register_system<BoundsSystem>(coordinator.make_signature<Transform, Bounds>());
  }
};

} // namespace

TEST_CASE("BoundsSystem keeps entities inside their bounds", "[bounds]") {
  BoundsWorld world;
  const Entity entity = world.coordinator.create_entity();
  world.coordinator.add_component(entity, Transform{});
  world.coordinator.add_component(entity, Bounds{.min_x = 10, .max_x = 90});
  auto& position = world.coordinator.get_component<Transform>(entity).position;

  SECTION("past the left edge") {
    position = {-5, 20};
    world.bounds->update(world.coordinator);
    REQUIRE(position == Vec2{10, 20});
  }

  SECTION("past the right edge") {
    position = {200, 20};
    world.bounds->update(world.coordinator);
    REQUIRE(position == Vec2{90, 20});
  }

  SECTION("inside, nothing changes") {
    position = {50, 20};
    world.bounds->update(world.coordinator);
    REQUIRE(position == Vec2{50, 20});
  }

  SECTION("exactly on an edge, nothing changes") {
    position = {90, 20};
    world.bounds->update(world.coordinator);
    REQUIRE(position == Vec2{90, 20});
  }
}

TEST_CASE("BoundsSystem leaves entities without Bounds alone", "[bounds]") {
  BoundsWorld world;
  const Entity bullet = world.coordinator.create_entity();
  world.coordinator.add_component(bullet, Transform{.position = {-500, 0}});

  world.bounds->update(world.coordinator);

  REQUIRE(world.coordinator.get_component<Transform>(bullet).position == Vec2{-500, 0});
}
