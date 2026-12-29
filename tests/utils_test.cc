#include <catch2/catch_test_macros.hpp>

#include "utils.h"

TEST_CASE("The window starts as large as the screen allows", "[utils]") {
  // A laptop, with and without a taskbar
  REQUIRE(utils::window_scale(1366, 728) == 2);
  REQUIRE(utils::window_scale(1366, 768) == 2);
  // A full HD screen with a taskbar
  REQUIRE(utils::window_scale(1920, 1032) == 3);
  REQUIRE(utils::window_scale(2560, 1392) == 4);
}

TEST_CASE("The window uses the next scale as soon as it fits", "[utils]") {
  // 3x is 672 x 768, and the title bar needs 40 more
  REQUIRE(utils::window_scale(1920, 808) == 3);
  REQUIRE(utils::window_scale(1920, 807) == 2);
  REQUIRE(utils::window_scale(672, 2000) == 3);
  REQUIRE(utils::window_scale(671, 2000) == 2);
}

TEST_CASE("The window leaves room for its title bar", "[utils]") {
  // Exactly as tall as the game at 3x, so the title bar wouldn't fit
  REQUIRE(utils::window_scale(1920, 3 * utils::original_height) == 2);
}

TEST_CASE("The window fits on a screen that is taller than wide", "[utils]") {
  REQUIRE(utils::window_scale(600, 1920) == 2);
}

TEST_CASE("The window never starts larger than the game's picture", "[utils]") {
  REQUIRE(utils::window_scale(7680, 4320) == utils::pixel_scale);
}

TEST_CASE("The window is never smaller than the original screen", "[utils]") {
  REQUIRE(utils::window_scale(100, 30) == 1);
}
