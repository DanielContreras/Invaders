#ifndef SHIELDS_H_
#define SHIELDS_H_

#include "components/shield.h"
#include "math/rect.h"
#include "math/vec2.h"
#include "utils.h"

/// Where the shields are, and how they get damaged.
///
/// Boxes are in the shield's own pixels: {0, 0} is its top-left corner.
namespace invaders::shields {

constexpr int count = 4; ///< How many shields there are.

/// Which way a bullet flies.
enum class Direction {
  up,  ///< The player's bullets.
  down ///< The invaders' bullets.
};

/// Where a shield is, at the same place as in the original game.
///
/// @param index Which shield, from 0 to count - 1, counting from the left.
/// @return Its top-left corner, in window pixels.
constexpr Vec2 position(int index) {
  constexpr float scale = utils::pixel_scale;
  // From one shield's left edge to the next one's
  constexpr int spacing = 45;

  return {(32 + index * spacing) * scale, 192 * scale};
}

/// Creates a shield without any damage.
Shield create();

/// Blows a hole in a shield if a bullet touches one of its pixels.
///
/// A bullet can also be inside an earlier hole. Then nothing happens, and it flies on.
///
/// @param shield The shield, which loses the pixels around the hit.
/// @param bullet The bullet's box.
/// @param direction Which way the bullet flies, so the hole starts at the side it came from.
/// @return Whether the bullet hit something.
bool hit(Shield& shield, const Rect& bullet, Direction direction);

/// Takes away every pixel that a box touches, like an invader does when it walks over a shield.
///
/// @return Whether there was anything left to take away.
bool erase(Shield& shield, const Rect& box);

} // namespace invaders::shields

#endif // SHIELDS_H_
