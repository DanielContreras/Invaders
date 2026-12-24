#include <set>

#include <catch2/catch_test_macros.hpp>

#include "components/destroy_off_screen.h"
#include "components/renderable.h"
#include "components/transform.h"
#include "core/coordinator.h"
#include "systems/off_screen_system.h"
#include "utils.h"

using namespace invaders;

namespace {

// Matches everything with a Transform, so the tests can see which entities still exist
struct AllEntities : System {};

// A coordinator with the components and the system registered, like Game::init does
struct OffScreenWorld {
  Coordinator coordinator;
  OffScreenSystem* off_screen = nullptr;
  AllEntities* all = nullptr;

  OffScreenWorld() {
    coordinator.register_component<DestroyOffScreen>();
    coordinator.register_component<Renderable>();
    coordinator.register_component<Transform>();
    off_screen = &coordinator.register_system<OffScreenSystem>(
      coordinator.make_signature<DestroyOffScreen, Transform, Renderable>());
    all = &coordinator.register_system<AllEntities>(coordinator.make_signature<Transform>());
  }

  // Adds something 5x4 pixels, drawn at twice its size: 10x8 pixels on screen
  Entity add_sprite(Vec2 position) {
    const Entity entity = coordinator.create_entity();
    coordinator.add_component(entity, Transform{.position = position, .scale = {2, 2}});
    coordinator.add_component(entity, Renderable{.source = {0, 0, 5, 4}});
    return entity;
  }

  Entity add_marked(Vec2 position) {
    const Entity entity = add_sprite(position);
    coordinator.add_component(entity, DestroyOffScreen{});
    return entity;
  }
};

} // namespace

TEST_CASE("Marked entities are destroyed once they're fully off screen", "[off_screen]") {
  OffScreenWorld world;

  SECTION("off the left") { world.add_marked({-10, 100}); }
  SECTION("off the right") { world.add_marked({utils::width, 100}); }
  SECTION("off the top") { world.add_marked({100, -8}); }
  SECTION("off the bottom") { world.add_marked({100, utils::height}); }

  world.off_screen->update(world.coordinator);

  REQUIRE(world.all->entities_.empty());
}

TEST_CASE("Marked entities stay while any part of them is on screen", "[off_screen]") {
  OffScreenWorld world;

  SECTION("in the middle") { world.add_marked({100, 100}); }
  SECTION("partly off the left") { world.add_marked({-9, 100}); }
  SECTION("partly off the right") { world.add_marked({utils::width - 1, 100}); }
  SECTION("partly off the top") { world.add_marked({100, -7}); }
  SECTION("partly off the bottom") { world.add_marked({100, utils::height - 1}); }

  world.off_screen->update(world.coordinator);

  REQUIRE(world.all->entities_.size() == 1);
}

TEST_CASE("Several entities can be destroyed in one update", "[off_screen]") {
  OffScreenWorld world;
  world.add_marked({100, -100});
  world.add_marked({200, -100});
  const Entity on_screen = world.add_marked({300, 100});
  world.add_marked({400, -100});

  world.off_screen->update(world.coordinator);

  REQUIRE(world.all->entities_ == std::set{on_screen});
}

TEST_CASE("Entities that aren't marked stay, even off screen", "[off_screen]") {
  OffScreenWorld world;
  const Entity unmarked = world.add_sprite({-500, -500});

  world.off_screen->update(world.coordinator);

  REQUIRE(world.all->entities_ == std::set{unmarked});
}
