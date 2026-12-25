#include <catch2/catch_test_macros.hpp>

#include "math/rect.h"

using invaders::overlaps;
using invaders::Rect;

TEST_CASE("Rectangles that share area overlap", "[rect]") {
  const Rect rect{10, 10, 20, 20};

  SECTION("partly") { REQUIRE(overlaps(rect, Rect{25, 25, 20, 20})); }
  SECTION("one inside the other") { REQUIRE(overlaps(rect, Rect{15, 15, 2, 2})); }
  SECTION("the same rectangle") { REQUIRE(overlaps(rect, rect)); }
  SECTION("crossing, with no corner inside the other") {
    REQUIRE(overlaps(rect, Rect{0, 15, 100, 2}));
  }
}

TEST_CASE("Rectangles that are apart don't overlap", "[rect]") {
  const Rect rect{10, 10, 20, 20};

  SECTION("to the left") { REQUIRE_FALSE(overlaps(rect, Rect{0, 10, 5, 20})); }
  SECTION("to the right") { REQUIRE_FALSE(overlaps(rect, Rect{40, 10, 5, 20})); }
  SECTION("above") { REQUIRE_FALSE(overlaps(rect, Rect{10, 0, 20, 5})); }
  SECTION("below") { REQUIRE_FALSE(overlaps(rect, Rect{10, 40, 20, 5})); }
}

TEST_CASE("Rectangles that only touch don't overlap", "[rect]") {
  const Rect rect{10, 10, 20, 20};

  REQUIRE_FALSE(overlaps(rect, Rect{30, 10, 20, 20}));
  REQUIRE_FALSE(overlaps(rect, Rect{10, 30, 20, 20}));
}
