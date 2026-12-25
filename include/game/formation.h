#ifndef FORMATION_H_
#define FORMATION_H_

#include <SDL.h>

#include "components/invader.h"
#include "math/rect.h"
#include "math/vec2.h"
#include "utils.h"

// Where each invader starts, and what it looks like. Rows count from the top, columns from the
// left, and both start at 0
namespace invaders::formation {

constexpr int rows = 5;
constexpr int columns = 11;

// In the original screen's pixels, like the sprites
constexpr int sprite_width = 12;
constexpr int sprite_height = 8;
// Each type has two frames for its walk, side by side in invaders.png
constexpr int frame_count = 2;
// From one invader's left (or top) edge to the next one's
constexpr int spacing = 16;
constexpr int top = 64;

// One row of squids, then two of crabs, then two of octopuses
constexpr InvaderType type_in_row(int row) {
  if (row == 0) {
    return InvaderType::squid;
  }
  return row <= 2 ? InvaderType::crab : InvaderType::octopus;
}

// The type's first frame in invaders.png, which has one row per type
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

// The part of the sprite the invader fills. Crabs and squids are narrower than their 12 pixels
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

// The invader's top-left corner on screen, with the whole formation centered
constexpr Vec2 position(int row, int column) {
  constexpr float scale = utils::pixel_scale;
  constexpr float width = ((columns - 1) * spacing + sprite_width) * scale;
  constexpr float left = (utils::width - width) / 2;

  return {left + column * spacing * scale, (top + row * spacing) * scale};
}

} // namespace invaders::formation

#endif // FORMATION_H_
