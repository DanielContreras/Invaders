#include <catch2/catch_test_macros.hpp>

#include "components/animation.h"
#include "components/invader.h"
#include "components/renderable.h"
#include "components/transform.h"
#include "core/coordinator.h"
#include "printers.h"
#include "systems/fleet_system.h"
#include "utils.h"

using namespace invaders;

namespace {

constexpr float step = FleetSystem::step_size;
constexpr float drop = FleetSystem::drop_size;
// How wide the test invaders are on screen
constexpr float invader_width = 20;

// A coordinator with the components and the system registered, like Game::init does
struct FleetWorld {
  Coordinator coordinator;
  FleetSystem* fleet = nullptr;

  FleetWorld() {
    coordinator.register_component<Animation>();
    coordinator.register_component<Invader>();
    coordinator.register_component<Renderable>();
    coordinator.register_component<Transform>();
    fleet = &coordinator.register_system<FleetSystem>(
      coordinator.make_signature<Invader, Animation, Transform, Renderable>());
  }

  // 10x8 pixels, drawn at twice its size
  Entity add_invader(Vec2 position) {
    const Entity entity = coordinator.create_entity();
    coordinator.add_component(entity, Transform{.position = position, .scale = {2, 2}});
    coordinator.add_component(entity, Renderable{.source = {0, 0, 10, 8}});
    coordinator.add_component(entity, Animation{.frame_count = 2});
    coordinator.add_component(entity, Invader{});
    return entity;
  }

  // Waits exactly long enough for one step
  void take_step() { fleet->update(coordinator, fleet->step_interval()); }

  Vec2 position(Entity entity) { return coordinator.get_component<Transform>(entity).position; }
};

} // namespace

TEST_CASE("The fleet moves in steps", "[fleet]") {
  FleetWorld world;
  const Entity invader = world.add_invader({100, 100});
  const float half = world.fleet->step_interval() / 2;

  world.fleet->update(world.coordinator, half);
  REQUIRE(world.position(invader) == Vec2{100, 100});

  world.fleet->update(world.coordinator, half);
  REQUIRE(world.position(invader) == Vec2{100 + step, 100});
}

TEST_CASE("One invader at the edge turns the whole fleet around", "[fleet]") {
  FleetWorld world;
  const float right_edge = utils::width - invader_width;
  const Entity middle = world.add_invader({400, 100});
  const Entity last = world.add_invader({right_edge, 100});

  // Drops instead of stepping sideways
  world.take_step();
  REQUIRE(world.position(middle) == Vec2{400, 100 + drop});
  REQUIRE(world.position(last) == Vec2{right_edge, 100 + drop});

  // Then goes the other way
  world.take_step();
  REQUIRE(world.position(middle) == Vec2{400 - step, 100 + drop});
  REQUIRE(world.position(last) == Vec2{right_edge - step, 100 + drop});
}

TEST_CASE("The fleet turns around at both edges and stays on screen", "[fleet]") {
  FleetWorld world;
  const Entity invader = world.add_invader({400, 0});
  int turns = 0;

  for (int i = 0; i < 500; ++i) {
    const float y = world.position(invader).y;
    world.take_step();
    if (world.position(invader).y > y) {
      ++turns;
    }
    REQUIRE(world.position(invader).x >= 0);
    REQUIRE(world.position(invader).x + invader_width <= utils::width);
  }

  REQUIRE(turns >= 2);
}

TEST_CASE("The fleet speeds up as invaders are destroyed", "[fleet]") {
  FleetWorld world;
  world.add_invader({100, 100});
  const Entity destroyed = world.add_invader({200, 100});
  const float before = world.fleet->step_interval();

  world.coordinator.destroy_entity(destroyed);

  REQUIRE(world.fleet->step_interval() == before / 2);
}

TEST_CASE("A long frame takes every step it's worth", "[fleet]") {
  FleetWorld world;
  const Entity invader = world.add_invader({100, 100});

  world.fleet->update(world.coordinator, world.fleet->step_interval() * 3.5f);

  REQUIRE(world.position(invader) == Vec2{100 + 3 * step, 100});
}

TEST_CASE("Invaders change frame with every step", "[fleet]") {
  FleetWorld world;
  // One step away from the right edge, so the second step is a drop
  const Entity invader = world.add_invader({utils::width - invader_width - step, 100});
  const auto& source = world.coordinator.get_component<Renderable>(invader).source;

  world.take_step();
  REQUIRE(source.x == 10);

  world.take_step();
  REQUIRE(world.position(invader).y == 100 + drop);
  REQUIRE(source.x == 0);
}

TEST_CASE("An empty fleet does nothing", "[fleet]") {
  FleetWorld world;

  world.fleet->update(world.coordinator, 1.0f);

  REQUIRE(world.fleet->entities_.empty());
}

TEST_CASE("The fleet reaches a height once its lowest invader is below it", "[fleet]") {
  FleetWorld world;
  world.add_invader({100, 100});
  // 16 pixels tall on screen, so its bottom edge is at 216
  const Entity lowest = world.add_invader({100, 200});

  REQUIRE(world.fleet->reached(world.coordinator, 215));
  // Only touching it doesn't count
  REQUIRE_FALSE(world.fleet->reached(world.coordinator, 216));

  world.coordinator.destroy_entity(lowest);
  REQUIRE_FALSE(world.fleet->reached(world.coordinator, 215));
}

TEST_CASE("A new fleet marches to the right again", "[fleet]") {
  FleetWorld world;
  const Entity old = world.add_invader({utils::width - invader_width, 100});
  // Turns around at the right edge, so the old fleet would go left from here
  world.take_step();
  world.coordinator.destroy_entity(old);

  world.fleet->reset();
  const Entity invader = world.add_invader({400, 100});
  world.take_step();

  REQUIRE(world.position(invader) == Vec2{400 + step, 100});
}
