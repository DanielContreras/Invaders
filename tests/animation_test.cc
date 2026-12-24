#include <catch2/catch_test_macros.hpp>

#include "components/animation.h"
#include "components/renderable.h"

using namespace invaders;

TEST_CASE("An animation goes through its frames and starts over", "[animation]") {
  Animation animation{.frame_count = 3};
  Renderable renderable{.source = {0, 16, 12, 8}};

  next_frame(animation, renderable);
  REQUIRE(renderable.source.x == 12);

  next_frame(animation, renderable);
  REQUIRE(renderable.source.x == 24);

  next_frame(animation, renderable);
  REQUIRE(renderable.source.x == 0);
}

TEST_CASE("Changing frames keeps the sprite's row and size", "[animation]") {
  Animation animation{.frame_count = 2};
  Renderable renderable{.source = {0, 16, 12, 8}};

  next_frame(animation, renderable);

  REQUIRE(renderable.source.y == 16);
  REQUIRE(renderable.source.w == 12);
  REQUIRE(renderable.source.h == 8);
}

TEST_CASE("An animation with one frame never changes", "[animation]") {
  Animation animation;
  Renderable renderable{.source = {0, 0, 12, 8}};

  next_frame(animation, renderable);

  REQUIRE(renderable.source.x == 0);
}
