#include <catch2/catch_test_macros.hpp>

#include "components/rigid_body.h"
#include "components/transform.h"
#include "core/coordinator.h"
#include "core/steps.h"
#include "math/rect.h"
#include "systems/movement_system.h"
#include "utils.h"

using namespace invaders;

TEST_CASE("A normal frame is a single step", "[steps]") {
  REQUIRE(step_count(1.0f / utils::screen_fps, utils::max_step) == 1);
}

TEST_CASE("A frame without any time is still a step", "[steps]") {
  REQUIRE(step_count(0.0f, utils::max_step) == 1);
}

TEST_CASE("A slow frame is split into as few steps as possible", "[steps]") {
  REQUIRE(step_count(0.25f, 0.25f) == 1);
  REQUIRE(step_count(0.26f, 0.25f) == 2);
  REQUIRE(step_count(0.5f, 0.25f) == 2);
  REQUIRE(step_count(0.9f, 0.25f) == 4);
}

TEST_CASE("A bullet can't skip a single pixel in the slowest frame", "[steps]") {
  Coordinator coordinator;
  coordinator.register_component<RigidBody>();
  coordinator.register_component<Transform>();
  auto& movement =
    coordinator.register_system<MovementSystem>(coordinator.make_signature<Transform, RigidBody>());

  constexpr float pixel = utils::pixel_scale;
  // The player's bullet is the fastest thing in the game. It's 4 pixels tall
  constexpr float speed = 240 * pixel;
  constexpr Rect target{0, 500, pixel, pixel};

  const int steps = step_count(utils::max_dt, utils::max_step);

  // The bullet can start anywhere, so try every distance that it covers in one frame
  for (int distance = 0; distance < 96; ++distance) {
    const Entity bullet = coordinator.create_entity();
    const float start = target.y + target.height + static_cast<float>(distance);
    coordinator.add_component(bullet, Transform{.position = {0, start}});
    coordinator.add_component(bullet, RigidBody{.velocity = {0, -speed}});

    // Two frames, so it always gets past the target
    bool hit = false;
    for (int i = 0; i < 2 * steps; ++i) {
      movement.update(coordinator, utils::max_dt / static_cast<float>(steps));
      const Vec2 position = coordinator.get_component<Transform>(bullet).position;
      hit = hit || overlaps(Rect{position.x, position.y, pixel, 4 * pixel}, target);
    }
    coordinator.destroy_entity(bullet);

    INFO("The bullet starts " << distance << " window pixels below the target");
    REQUIRE(hit);
  }
}
