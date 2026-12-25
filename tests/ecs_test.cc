#include <set>

#include <catch2/catch_test_macros.hpp>

#include "components/renderable.h"
#include "components/rigid_body.h"
#include "components/transform.h"
#include "core/coordinator.h"
#include "printers.h"

using namespace invaders;

namespace {

// A system with no behaviour, so the tests can check which entities it matches
struct TestSystem : System {};

} // namespace

TEST_CASE("Systems track the entities that match their signature", "[ecs]") {
  Coordinator coordinator;
  coordinator.register_component<Transform>();
  coordinator.register_component<RigidBody>();
  coordinator.register_component<Renderable>();
  auto& system =
    coordinator.register_system<TestSystem>(coordinator.make_signature<Transform, Renderable>());

  const Entity drawn = coordinator.create_entity();
  coordinator.add_component(drawn, Transform{});
  coordinator.add_component(drawn, Renderable{});

  const Entity not_drawn = coordinator.create_entity();
  coordinator.add_component(not_drawn, Transform{});
  coordinator.add_component(not_drawn, RigidBody{});

  REQUIRE(system.entities_ == std::set{drawn});

  // Catch2 runs the test case once per SECTION, starting from the top each time
  SECTION("removing a component takes the entity out") {
    coordinator.remove_component<Renderable>(drawn);
    REQUIRE(system.entities_.empty());
  }

  SECTION("destroying the entity takes it out") {
    coordinator.destroy_entity(drawn);
    REQUIRE(system.entities_.empty());
  }
}

TEST_CASE("Destroying an entity keeps the other entities' components", "[ecs]") {
  Coordinator coordinator;
  coordinator.register_component<Transform>();

  const Entity first = coordinator.create_entity();
  const Entity second = coordinator.create_entity();
  coordinator.add_component(first, Transform{.position = {5, 5}});
  coordinator.add_component(second, Transform{.position = {1, 2}});

  // ComponentArray fills the gap left by first by moving the last element into it
  coordinator.destroy_entity(first);

  REQUIRE(coordinator.get_component<Transform>(second).position == Vec2{1, 2});
}

TEST_CASE("The entity pool hands out max_entities unique ids", "[ecs]") {
  Coordinator coordinator;
  std::set<Entity> ids;

  for (Entity i = 0; i < max_entities; ++i) {
    ids.insert(coordinator.create_entity());
  }

  REQUIRE(ids.size() == max_entities);
  REQUIRE(*ids.rbegin() < max_entities);
}

TEST_CASE("has_component says whether an entity has a component", "[ecs]") {
  Coordinator coordinator;
  coordinator.register_component<Transform>();
  coordinator.register_component<RigidBody>();

  const Entity entity = coordinator.create_entity();
  coordinator.add_component(entity, Transform{});

  REQUIRE(coordinator.has_component<Transform>(entity));
  REQUIRE_FALSE(coordinator.has_component<RigidBody>(entity));

  SECTION("not after removing it") {
    coordinator.remove_component<Transform>(entity);
    REQUIRE_FALSE(coordinator.has_component<Transform>(entity));
  }

  SECTION("not after destroying the entity") {
    coordinator.destroy_entity(entity);
    REQUIRE_FALSE(coordinator.has_component<Transform>(entity));
  }
}
