#include <catch2/catch_test_macros.hpp>

#include "game/formation.h"
#include "game/march.h"

using namespace invaders;

namespace {

constexpr int full_fleet = formation::rows * formation::columns;

} // namespace

TEST_CASE("The march plays its notes in turn", "[march]") {
  March march;
  const float interval = March::interval(full_fleet);

  // Twice, to check that it starts over
  for (int i = 0; i < 2 * March::note_count; ++i) {
    REQUIRE_FALSE(march.update(full_fleet, interval / 2));
    REQUIRE(march.update(full_fleet, interval / 2) == i % March::note_count);
  }
}

TEST_CASE("The march gets faster with fewer invaders", "[march]") {
  for (int invaders = 1; invaders < full_fleet; ++invaders) {
    INFO(invaders << " invaders");
    REQUIRE(March::interval(invaders) > 0);
    REQUIRE(March::interval(invaders) <= March::interval(invaders + 1));
  }
  REQUIRE(March::interval(1) < March::interval(full_fleet));
}

TEST_CASE("The march is quiet without invaders", "[march]") {
  March march;
  REQUIRE_FALSE(march.update(0, 10));
}
