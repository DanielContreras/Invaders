#include <array>

#include <catch2/catch_test_macros.hpp>

#include "game/input.h"
#include "printers.h"

using invaders::InputState;
using invaders::read_input;

namespace {

// Stands in for SDL's keyboard state: one entry per key, 1 while it's held
using Keys = std::array<Uint8, SDL_NUM_SCANCODES>;

} // namespace

TEST_CASE("No keys held means no actions", "[input]") {
  const Keys keys{};

  REQUIRE(read_input(keys.data()) == InputState{});
}

TEST_CASE("The arrow keys and A/D move", "[input]") {
  Keys keys{};

  SECTION("left arrow") {
    keys[SDL_SCANCODE_LEFT] = 1;
    REQUIRE(read_input(keys.data()) == InputState{.left = true});
  }

  SECTION("A") {
    keys[SDL_SCANCODE_A] = 1;
    REQUIRE(read_input(keys.data()) == InputState{.left = true});
  }

  SECTION("right arrow") {
    keys[SDL_SCANCODE_RIGHT] = 1;
    REQUIRE(read_input(keys.data()) == InputState{.right = true});
  }

  SECTION("D") {
    keys[SDL_SCANCODE_D] = 1;
    REQUIRE(read_input(keys.data()) == InputState{.right = true});
  }
}

TEST_CASE("Space fires, and can be held while moving", "[input]") {
  Keys keys{};
  keys[SDL_SCANCODE_SPACE] = 1;
  keys[SDL_SCANCODE_LEFT] = 1;

  REQUIRE(read_input(keys.data()) == InputState{.left = true, .fire = true});
}
