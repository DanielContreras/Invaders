#include <catch2/catch_test_macros.hpp>

#include "game/hud.h"

using namespace invaders;

TEST_CASE("A score is shown with at least four digits", "[hud]") {
  REQUIRE(format_score(0) == "0000");
  REQUIRE(format_score(120) == "0120");
  REQUIRE(format_score(9990) == "9990");
}

TEST_CASE("A score with more than four digits is shown completely", "[hud]") {
  REQUIRE(format_score(12340) == "12340");
}
