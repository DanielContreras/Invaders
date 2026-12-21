#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "math/vec2.h"
#include "printers.h"

using invaders::Vec2;

TEST_CASE("Vec2 operators", "[math]") {
  // STATIC_REQUIRE checks at compile time, which also proves the operators are constexpr
  STATIC_REQUIRE(Vec2{1, 2} + Vec2{3, 4} == Vec2{4, 6});
  STATIC_REQUIRE(Vec2{3, 4} - Vec2{1, 1} == Vec2{2, 3});
  STATIC_REQUIRE(Vec2{1, 2} * 2.0f == Vec2{2, 4});
  STATIC_REQUIRE(2.0f * Vec2{1, 2} == Vec2{2, 4});
}

TEST_CASE("Vec2 moves a position by a scaled velocity", "[math]") {
  Vec2 position{10, 10};
  const Vec2 velocity{2, -1};

  position += velocity * 0.5f;

  REQUIRE(position == Vec2{11, 9.5f});
}

TEST_CASE("Vec2 length", "[math]") {
  // Floats are compared within a tolerance, never with ==
  REQUIRE_THAT(length(Vec2{3, 4}), Catch::Matchers::WithinRel(5.0f));
  REQUIRE(length(Vec2{}) == 0.0f);
}
