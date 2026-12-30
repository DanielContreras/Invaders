#include <catch2/catch_test_macros.hpp>

#include "game/formation.h"
#include "game/shields.h"
#include "printers.h"
#include "utils.h"

using namespace invaders;

TEST_CASE("Each row of the formation has its invader type", "[formation]") {
  REQUIRE(formation::type_in_row(0) == InvaderType::squid);
  REQUIRE(formation::type_in_row(1) == InvaderType::crab);
  REQUIRE(formation::type_in_row(2) == InvaderType::crab);
  REQUIRE(formation::type_in_row(3) == InvaderType::octopus);
  REQUIRE(formation::type_in_row(4) == InvaderType::octopus);
}

TEST_CASE("Each invader type has its own row in the sprite sheet", "[formation]") {
  REQUIRE(formation::sprite(InvaderType::octopus).y == 0);
  REQUIRE(formation::sprite(InvaderType::crab).y == 8);
  REQUIRE(formation::sprite(InvaderType::squid).y == 16);
}

TEST_CASE("The formation is centered on screen", "[formation]") {
  const float left_gap = formation::position(0, 0).x;
  const float right_edge =
    formation::position(0, formation::columns - 1).x + formation::sprite_width * utils::pixel_scale;

  REQUIRE(left_gap > 0);
  REQUIRE(left_gap == utils::width - right_edge);
}

TEST_CASE("Invaders are evenly spaced", "[formation]") {
  const float step = formation::spacing * utils::pixel_scale;

  REQUIRE(formation::position(0, 1) - formation::position(0, 0) == Vec2{step, 0});
  REQUIRE(formation::position(1, 0) - formation::position(0, 0) == Vec2{0, step});
}

TEST_CASE("Every wave after the first starts lower than the first", "[formation]") {
  REQUIRE(formation::wave_drop(0) == 0);
  REQUIRE(formation::wave_drop(1) == 24);
  REQUIRE(formation::wave_drop(8) == 56);
  // Starts over with the second wave's height, not with the first one's
  REQUIRE(formation::wave_drop(9) == 24);
}

TEST_CASE("No wave starts inside the shields", "[formation]") {
  const float lowest_row = formation::position(formation::rows - 1, 0).y;

  for (int wave = 0; wave < 20; ++wave) {
    INFO("Wave " << wave);
    const int below = formation::wave_drop(wave) + formation::sprite_height;
    const float bottom = lowest_row + static_cast<float>(below * utils::pixel_scale);
    REQUIRE(bottom <= shields::position(0).y);
  }
}

TEST_CASE("Each invader type's hitbox fits inside its sprite", "[formation]") {
  for (const InvaderType type : {InvaderType::squid, InvaderType::crab, InvaderType::octopus}) {
    const Rect box = formation::hitbox(type);

    REQUIRE(box.width > 0);
    REQUIRE(box.x >= 0);
    REQUIRE(box.x + box.width <= formation::sprite_width);
    REQUIRE(box.height == formation::sprite_height);
  }
}
