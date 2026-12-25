#include <catch2/catch_test_macros.hpp>

#include "components/animation.h"
#include "components/frame_timer.h"
#include "components/renderable.h"
#include "core/coordinator.h"
#include "systems/animation_system.h"

using namespace invaders;

namespace {

// A coordinator with the components and the system registered, like Game::init does
struct AnimationWorld {
  Coordinator coordinator;
  AnimationSystem* system = nullptr;

  AnimationWorld() {
    coordinator.register_component<Animation>();
    coordinator.register_component<FrameTimer>();
    coordinator.register_component<Renderable>();
    system = &coordinator.register_system<AnimationSystem>(
      coordinator.make_signature<Animation, FrameTimer, Renderable>());
  }

  // Four frames, 3 pixels wide
  Entity add_animated() {
    const Entity entity = coordinator.create_entity();
    coordinator.add_component(entity, Renderable{.source = {0, 8, 3, 7}});
    coordinator.add_component(entity, Animation{.frame_count = 4});
    return entity;
  }

  int source_x(Entity entity) { return coordinator.get_component<Renderable>(entity).source.x; }
};

} // namespace

TEST_CASE("An animation with a timer changes frame when its time is up", "[animation_system]") {
  AnimationWorld world;
  const Entity entity = world.add_animated();
  world.coordinator.add_component(entity, FrameTimer{.seconds_per_frame = 0.5f});

  world.system->update(world.coordinator, 0.25f);
  REQUIRE(world.source_x(entity) == 0);

  world.system->update(world.coordinator, 0.25f);
  REQUIRE(world.source_x(entity) == 3);

  SECTION("and starts over after the last frame") {
    for (int i = 0; i < 3; ++i) {
      world.system->update(world.coordinator, 0.5f);
    }
    REQUIRE(world.source_x(entity) == 0);
  }

  SECTION("more than once if a lot of time passes") {
    world.system->update(world.coordinator, 1.0f);
    REQUIRE(world.source_x(entity) == 9);
  }
}

TEST_CASE("An animation without a timer doesn't play by itself", "[animation_system]") {
  AnimationWorld world;
  const Entity entity = world.add_animated();

  world.system->update(world.coordinator, 10.0f);

  REQUIRE(world.source_x(entity) == 0);
}
