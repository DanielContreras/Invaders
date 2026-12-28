#include <catch2/catch_test_macros.hpp>

#include "game/bonus.h"

using namespace invaders;

TEST_CASE("The bonus ship is worth the most every 15 shots, starting at the 8th", "[bonus]") {
  for (int shot = 1; shot <= 100; ++shot) {
    INFO("Shot " << shot);
    REQUIRE((bonus::points(shot) == 300) == (shot % 15 == 8));
  }
}

TEST_CASE("The bonus ship is always worth 50, 100, 150 or 300 points", "[bonus]") {
  for (int shot = 1; shot <= 100; ++shot) {
    const int points = bonus::points(shot);
    INFO("Shot " << shot << " is worth " << points);
    REQUIRE((points == 50 || points == 100 || points == 150 || points == 300));
  }
}

TEST_CASE("Every shot changes the side that the bonus ship comes from", "[bonus]") {
  REQUIRE_FALSE(bonus::from_left(0));
  REQUIRE(bonus::from_left(1));
  REQUIRE_FALSE(bonus::from_left(2));
}
