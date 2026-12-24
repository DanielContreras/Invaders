#include <catch2/catch_test_macros.hpp>

#include "components/player.h"
#include "components/rigid_body.h"
#include "core/coordinator.h"
#include "game/input.h"
#include "printers.h"
#include "systems/player_system.h"

using namespace invaders;

namespace {

// A coordinator with the components and the system registered, like Game::init does
struct PlayerWorld {
  Coordinator coordinator;
  PlayerSystem* steering = nullptr;

  PlayerWorld() {
    coordinator.register_component<Player>();
    coordinator.register_component<RigidBody>();
    steering =
      &coordinator.register_system<PlayerSystem>(coordinator.make_signature<Player, RigidBody>());
  }
};

} // namespace

TEST_CASE("PlayerSystem sets the velocity from the input", "[player]") {
  PlayerWorld world;
  const Entity player = world.coordinator.create_entity();
  world.coordinator.add_component(player, Player{.speed = 100});
  // Already moving, so the checks for standing still prove that it stops
  world.coordinator.add_component(player, RigidBody{.velocity = {55, 0}});
  const auto& body = world.coordinator.get_component<RigidBody>(player);

  SECTION("left") {
    world.steering->update(world.coordinator, InputState{.left = true});
    REQUIRE(body.velocity == Vec2{-100, 0});
  }

  SECTION("right") {
    world.steering->update(world.coordinator, InputState{.right = true});
    REQUIRE(body.velocity == Vec2{100, 0});
  }

  SECTION("nothing held stops the ship") {
    world.steering->update(world.coordinator, InputState{});
    REQUIRE(body.velocity == Vec2{0, 0});
  }

  SECTION("left and right cancel out") {
    world.steering->update(world.coordinator, InputState{.left = true, .right = true});
    REQUIRE(body.velocity == Vec2{0, 0});
  }
}

TEST_CASE("PlayerSystem leaves entities without a Player alone", "[player]") {
  PlayerWorld world;
  const Entity invader = world.coordinator.create_entity();
  world.coordinator.add_component(invader, RigidBody{.velocity = {30, 0}});

  world.steering->update(world.coordinator, InputState{.left = true});

  REQUIRE(world.coordinator.get_component<RigidBody>(invader).velocity == Vec2{30, 0});
}
