#include <catch2/catch_test_macros.hpp>

#include "components/player_bullet.h"
#include "components/renderable.h"
#include "components/transform.h"
#include "core/coordinator.h"
#include "systems/player_bullet_system.h"

using namespace invaders;

namespace {

// A coordinator with the components and the system registered, like Game::init does
struct BulletWorld {
  Coordinator coordinator;
  PlayerBulletSystem* bullets = nullptr;

  BulletWorld() {
    coordinator.register_component<PlayerBullet>();
    coordinator.register_component<Renderable>();
    coordinator.register_component<Transform>();
    bullets = &coordinator.register_system<PlayerBulletSystem>(
      coordinator.make_signature<PlayerBullet, Transform, Renderable>());
  }

  // Adds something 4 pixels tall, drawn at twice its size: 8 pixels on screen
  Entity add_sprite(float y) {
    const Entity entity = coordinator.create_entity();
    coordinator.add_component(entity, Transform{.position = {50, y}, .scale = {2, 2}});
    coordinator.add_component(entity, Renderable{.source = {0, 0, 1, 4}});
    return entity;
  }

  void add_bullet(float y) { coordinator.add_component(add_sprite(y), PlayerBullet{}); }
};

} // namespace

TEST_CASE("A player bullet counts until it's fully off the top", "[bullet]") {
  BulletWorld world;

  SECTION("no bullets") { REQUIRE_FALSE(world.bullets->any_on_screen(world.coordinator)); }

  SECTION("on screen") {
    world.add_bullet(100);
    REQUIRE(world.bullets->any_on_screen(world.coordinator));
  }

  SECTION("partly off the top") {
    world.add_bullet(-7);
    REQUIRE(world.bullets->any_on_screen(world.coordinator));
  }

  SECTION("fully off the top") {
    world.add_bullet(-8);
    REQUIRE_FALSE(world.bullets->any_on_screen(world.coordinator));
  }

  SECTION("one off the top and one on screen") {
    world.add_bullet(-100);
    world.add_bullet(100);
    REQUIRE(world.bullets->any_on_screen(world.coordinator));
  }
}

TEST_CASE("Other sprites don't count as player bullets", "[bullet]") {
  BulletWorld world;
  world.add_sprite(100);

  REQUIRE_FALSE(world.bullets->any_on_screen(world.coordinator));
}
