#include <catch2/catch_test_macros.hpp>

#include "components/collider.h"
#include "components/transform.h"
#include "core/coordinator.h"
#include "systems/collision_system.h"

using namespace invaders;

namespace {

// A coordinator with the components and the system registered, like Game::init does
struct CollisionWorld {
  Coordinator coordinator;
  CollisionSystem* system = nullptr;

  CollisionWorld() {
    coordinator.register_component<Collider>();
    coordinator.register_component<Transform>();
    system = &coordinator.register_system<CollisionSystem>(
      coordinator.make_signature<Collider, Transform>());
  }

  Entity add(Transform transform, Rect box) {
    const Entity entity = coordinator.create_entity();
    coordinator.add_component(entity, transform);
    coordinator.add_component(entity, Collider{box});
    return entity;
  }

  std::vector<Collision> find() { return system->find_collisions(coordinator); }
};

constexpr Rect box{0, 0, 10, 10};

} // namespace

TEST_CASE("Overlapping entities are reported once", "[collision]") {
  CollisionWorld world;
  const Entity a = world.add(Transform{.position = {100, 100}}, box);
  const Entity b = world.add(Transform{.position = {105, 105}}, box);
  world.add(Transform{.position = {500, 500}}, box);

  const auto collisions = world.find();

  REQUIRE(collisions.size() == 1);
  REQUIRE(collisions[0].first == a);
  REQUIRE(collisions[0].second == b);
}

TEST_CASE("Every overlapping pair is reported", "[collision]") {
  CollisionWorld world;
  world.add(Transform{.position = {100, 100}}, box);
  world.add(Transform{.position = {102, 100}}, box);
  world.add(Transform{.position = {104, 100}}, box);

  REQUIRE(world.find().size() == 3);
}

TEST_CASE("Colliders grow with the entity's scale", "[collision]") {
  CollisionWorld world;
  // 10 pixels wide, so it ends at 110. At twice the size, it ends at 120
  const Entity big = world.add(Transform{.position = {100, 100}}, box);
  world.add(Transform{.position = {115, 100}}, box);
  REQUIRE(world.find().empty());

  world.coordinator.get_component<Transform>(big).scale = {2, 2};
  REQUIRE(world.find().size() == 1);
}

TEST_CASE("Only the collider's box counts, not the whole sprite", "[collision]") {
  CollisionWorld world;
  // The box starts 5 sprite pixels in, which is 10 on screen
  world.add(Transform{.position = {100, 100}, .scale = {2, 2}}, Rect{5, 0, 10, 10});

  SECTION("next to the box") {
    world.add(Transform{.position = {100, 100}}, box);
    REQUIRE(world.find().empty());
  }

  SECTION("on the box") {
    world.add(Transform{.position = {101, 100}}, box);
    REQUIRE(world.find().size() == 1);
  }
}
