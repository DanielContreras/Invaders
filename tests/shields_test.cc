#include <catch2/catch_test_macros.hpp>

#include "game/shields.h"

using namespace invaders;
using shields::Direction;

namespace {

int pixels_left(const Shield& shield) {
  int count = 0;
  for (const auto& row : shield.pixels) {
    for (const bool pixel : row) {
      count += pixel ? 1 : 0;
    }
  }
  return count;
}

// How many bullets it takes to get through the shield at this x
int bullets_to_break_through(Shield shield, float x, Direction direction) {
  int bullets = 0;
  // As tall as the shield, so it touches every pixel on its way
  while (shields::hit(shield, {x, 0, 1, Shield::height}, direction)) {
    ++bullets;
  }
  return bullets;
}

} // namespace

TEST_CASE("The shields are on screen and don't touch each other", "[shields]") {
  constexpr float width = Shield::width * utils::pixel_scale;

  REQUIRE(shields::position(0).x > 0);
  for (int i = 1; i < shields::count; ++i) {
    REQUIRE(shields::position(i).x > shields::position(i - 1).x + width);
  }
  REQUIRE(shields::position(shields::count - 1).x + width < utils::width);
}

TEST_CASE("A bullet from below damages the bottom of a shield", "[shields]") {
  Shield shield = shields::create();
  // Through the left foot
  REQUIRE(shields::hit(shield, {3, 14, 1, 4}, Direction::up));

  REQUIRE_FALSE(shield.pixels[15][3]);
  REQUIRE(shield.pixels[5][3]);
}

TEST_CASE("A bullet from above damages the top of a shield", "[shields]") {
  Shield shield = shields::create();
  REQUIRE(shields::hit(shield, {10, -5, 3, 7}, Direction::down));

  REQUIRE_FALSE(shield.pixels[0][10]);
  REQUIRE(shield.pixels[10][10]);
}

TEST_CASE("A bullet that touches no pixel flies on", "[shields]") {
  Shield shield = shields::create();
  const int before = pixels_left(shield);

  SECTION("in the arch at the bottom") {
    REQUIRE_FALSE(shields::hit(shield, {10, 13, 1, 3}, Direction::up));
  }

  SECTION("at the round corner") {
    REQUIRE_FALSE(shields::hit(shield, {0, 0, 1, 4}, Direction::down));
  }

  SECTION("outside the shield") {
    REQUIRE_FALSE(shields::hit(shield, {-5, 4, 3, 7}, Direction::down));
    REQUIRE_FALSE(shields::hit(shield, {30, 4, 3, 7}, Direction::down));
  }

  REQUIRE(pixels_left(shield) == before);
}

TEST_CASE("Breaking through takes a few bullets, and as many from both sides", "[shields]") {
  const Shield shield = shields::create();
  const int from_below = bullets_to_break_through(shield, 3, Direction::up);
  const int from_above = bullets_to_break_through(shield, 3, Direction::down);

  REQUIRE(from_below == from_above);
  REQUIRE(from_below >= 3);
  REQUIRE(from_below <= 6);
}

TEST_CASE("An invader takes away what it walks over", "[shields]") {
  Shield shield = shields::create();
  // The left half
  const Rect invader{-1, 0, 12, 16};

  REQUIRE(shields::erase(shield, invader));
  REQUIRE_FALSE(shield.pixels[8][0]);
  REQUIRE_FALSE(shield.pixels[8][10]);
  REQUIRE(shield.pixels[8][11]);

  // Nothing is left there the second time
  REQUIRE_FALSE(shields::erase(shield, invader));
}
