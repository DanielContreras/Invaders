#ifndef FORMATION_H_
#define FORMATION_H_

#include <SDL.h>

#include <array>
#include <cstddef>

#include "components/invader.h"
#include "math/rect.h"
#include "math/vec2.h"
#include "utils.h"

/// Where each invader starts, and what it looks like.
///
/// Rows count from the top, columns from the left, and both start at 0. Sizes are in the original
/// screen's pixels, like the sprites. utils::pixel_scale turns them into window pixels.
namespace invaders::formation {

constexpr int rows = 5;     ///< How many rows of invaders there are.
constexpr int columns = 11; ///< How many invaders there are in a row.

constexpr int sprite_width = 12; ///< How wide every invader's sprite is, even the narrow ones.
constexpr int sprite_height = 8; ///< How tall every invader's sprite is.
/// How many frames each type has for its walk, side by side in invaders.png.
constexpr int frame_count = 2;
/// The distance from one invader's left (or top) edge to the next one's.
constexpr int spacing = 16;
/// The distance from the top of the screen to the first row's top edge, in the first wave.
constexpr int top = 64;

/// How much lower than the first wave a wave starts, like in the original game.
///
/// The 8 waves after the first one get lower and lower. After that, those 8 repeat.
///
/// @param wave Which wave, counting from 0.
constexpr int wave_drop(int wave) {
  if (wave == 0) {
    return 0;
  }
  constexpr std::array drops{24, 40, 48, 48, 48, 56, 56, 56};
  return drops[static_cast<std::size_t>(wave - 1) % drops.size()];
}

/// Which type of invader a row has: one row of squids, then two of crabs, then the octopuses.
constexpr InvaderType type_in_row(int row) {
  if (row == 0) {
    return InvaderType::squid;
  }
  return row <= 2 ? InvaderType::crab : InvaderType::octopus;
}

/// Where a type's first frame is in invaders.png, which has one row per type.
constexpr SDL_Rect sprite(InvaderType type) {
  int sheet_row = 0;
  switch (type) {
  case InvaderType::octopus:
    sheet_row = 0;
    break;
  case InvaderType::crab:
    sheet_row = 1;
    break;
  case InvaderType::squid:
    sheet_row = 2;
    break;
  }
  return {0, sheet_row * sprite_height, sprite_width, sprite_height};
}

/// The part of its sprite that a type fills, for its Collider.
///
/// Crabs and squids are narrower than sprite_width.
constexpr Rect hitbox(InvaderType type) {
  switch (type) {
  case InvaderType::octopus:
    return {0, 0, 12, sprite_height};
  case InvaderType::crab:
    return {0, 0, 11, sprite_height};
  case InvaderType::squid:
    return {2, 0, 8, sprite_height};
  }
  return {};
}

/// Where an invader starts in the first wave, with the whole formation centered.
///
/// @param row The invader's row, from 0 to rows - 1.
/// @param column The invader's column, from 0 to columns - 1.
/// @return Its top-left corner, in window pixels.
constexpr Vec2 position(int row, int column) {
  constexpr float scale = utils::pixel_scale;
  constexpr float width = ((columns - 1) * spacing + sprite_width) * scale;
  constexpr float left = (utils::width - width) / 2;

  return {left + column * spacing * scale, (top + row * spacing) * scale};
}

} // namespace invaders::formation

#endif // FORMATION_H_
