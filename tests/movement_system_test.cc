#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "components/rigid_body.h"
#include "components/transform.h"
#include "core/coordinator.h"
#include "printers.h"
#include "systems/movement_system.h"

using namespace invaders;

namespace {

// A coordinator with the components and the system registered, like Game::init does
struct World {
  Coordinator coordinator;
  MovementSystem* movement = nullptr;

  World() {
    coordinator.register_component<Transform>();
    coordinator.register_component<RigidBody>();
    movement = &coordinator.register_system<MovementSystem>(
      coordinator.make_signature<Transform, RigidBody>());
  }
};

} // namespace

TEST_CASE("MovementSystem moves entities by velocity times dt", "[movement]") {
  World world;
  const Entity entity = world.coordinator.create_entity();
  world.coordinator.add_component(entity, Transform{.position = {10, 10}});
  world.coordinator.add_component(entity, RigidBody{.velocity = {100, -50}});

  world.movement->update(world.coordinator, 0.5f);

  REQUIRE(world.coordinator.get_component<Transform>(entity).position == Vec2{60, -15});
}

TEST_CASE("MovementSystem applies acceleration to velocity", "[movement]") {
  World world;
  const Entity entity = world.coordinator.create_entity();
  world.coordinator.add_component(entity, Transform{});
  world.coordinator.add_component(entity, RigidBody{.acceleration = {0, 10}});

  world.movement->update(world.coordinator, 1.0f);

  REQUIRE(world.coordinator.get_component<RigidBody>(entity).velocity == Vec2{0, 10});
  REQUIRE(world.coordinator.get_component<Transform>(entity).position == Vec2{0, 10});
}

TEST_CASE("MovementSystem leaves entities without a RigidBody alone", "[movement]") {
  World world;
  const Entity entity = world.coordinator.create_entity();
  world.coordinator.add_component(entity, Transform{.position = {5, 5}});

  world.movement->update(world.coordinator, 1.0f);

  REQUIRE(world.coordinator.get_component<Transform>(entity).position == Vec2{5, 5});
}

TEST_CASE("Movement covers the same distance at any frame rate", "[movement]") {
  // Moves an entity at 120 pixels per second for one second, split into frame_count frames
  const auto distance_after_one_second = [](int frame_count) {
    World world;
    const Entity entity = world.coordinator.create_entity();
    world.coordinator.add_component(entity, Transform{});
    world.coordinator.add_component(entity, RigidBody{.velocity = {120, 0}});

    for (int frame = 0; frame < frame_count; ++frame) {
      world.movement->update(world.coordinator, 1.0f / static_cast<float>(frame_count));
    }
    return world.coordinator.get_component<Transform>(entity).position.x;
  };

  REQUIRE_THAT(distance_after_one_second(30), Catch::Matchers::WithinAbs(120.0f, 0.01f));
  REQUIRE_THAT(distance_after_one_second(60), Catch::Matchers::WithinAbs(120.0f, 0.01f));
  REQUIRE_THAT(distance_after_one_second(144), Catch::Matchers::WithinAbs(120.0f, 0.01f));
}
