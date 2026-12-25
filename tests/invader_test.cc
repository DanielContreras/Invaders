#include <catch2/catch_test_macros.hpp>

#include "components/invader.h"

using namespace invaders;

TEST_CASE("Invaders higher up are worth more points", "[invader]") {
  REQUIRE(points(InvaderType::octopus) == 10);
  REQUIRE(points(InvaderType::crab) == 20);
  REQUIRE(points(InvaderType::squid) == 30);
}
