#include "game/shields.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <string_view>

namespace invaders::shields {

namespace {

// A new shield. Every # is a pixel
constexpr std::array<std::string_view, Shield::height> shape{
  ".....############.....", //
  "...################...", //
  "..##################..", //
  ".####################.", //
  ".####################.", //
  "######################", //
  "######################", //
  "######################", //
  "######################", //
  "######################", //
  "######################", //
  "########......########", //
  "#######........#######", //
  "######..........######", //
  "######..........######", //
  "######..........######", //
};

// The hole that a bullet makes. Every # takes a pixel away, and the ragged edge leaves crumbs
constexpr int hole_size = 8;
constexpr std::array<std::string_view, hole_size> hole{
  "#..#...#", //
  "..#..#..", //
  ".######.", //
  "########", //
  "########", //
  ".######.", //
  "..#..#..", //
  "#...#..#", //
};

// The pixels that a box touches, also partly. The ends aren't included
struct PixelRange {
  int left;
  int top;
  int right;
  int bottom;
};

// Leaves out the part of the box that's outside the shield
PixelRange pixels_in(const Rect& box) {
  return {.left = std::max(static_cast<int>(std::floor(box.x)), 0),
          .top = std::max(static_cast<int>(std::floor(box.y)), 0),
          .right = std::min(static_cast<int>(std::ceil(box.x + box.width)), Shield::width),
          .bottom = std::min(static_cast<int>(std::ceil(box.y + box.height)), Shield::height)};
}

// Takes away the pixels around a point
void blow_hole(Shield& shield, int center_x, int center_y) {
  const int left = center_x - hole_size / 2;
  const int top = center_y - hole_size / 2;

  for (int y = 0; y < hole_size; ++y) {
    for (int x = 0; x < hole_size; ++x) {
      const int shield_x = left + x;
      const int shield_y = top + y;
      const bool inside =
        shield_x >= 0 && shield_x < Shield::width && shield_y >= 0 && shield_y < Shield::height;

      if (inside && hole[y][x] == '#') {
        shield.pixels[shield_y][shield_x] = false;
      }
    }
  }
}

} // namespace

Shield create() {
  Shield shield;
  for (int y = 0; y < Shield::height; ++y) {
    for (int x = 0; x < Shield::width; ++x) {
      shield.pixels[y][x] = shape[y][x] == '#';
    }
  }
  return shield;
}

bool hit(Shield& shield, const Rect& bullet, Direction direction) {
  const PixelRange range = pixels_in(bullet);

  // Start at the side the bullet comes from, so the first pixel found is the one it hit
  for (int i = 0; i < range.bottom - range.top; ++i) {
    const int y = direction == Direction::up ? range.bottom - 1 - i : range.top + i;

    for (int x = range.left; x < range.right; ++x) {
      if (shield.pixels[y][x]) {
        // The hole's middle is between two rows. This makes it equally deep from both sides
        blow_hole(shield, x, direction == Direction::up ? y : y + 1);
        return true;
      }
    }
  }
  return false;
}

bool erase(Shield& shield, const Rect& box) {
  const PixelRange range = pixels_in(box);
  bool erased = false;

  for (int y = range.top; y < range.bottom; ++y) {
    for (int x = range.left; x < range.right; ++x) {
      erased = erased || shield.pixels[y][x];
      shield.pixels[y][x] = false;
    }
  }
  return erased;
}

} // namespace invaders::shields
