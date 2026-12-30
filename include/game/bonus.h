#ifndef BONUS_H_
#define BONUS_H_

#include <array>
#include <cstddef>

/// When the bonus ship comes, and what it's worth, like in the original game.
///
/// Sizes are in the original screen's pixels, like the sprites. utils::pixel_scale turns them into
/// window pixels.
namespace invaders::bonus {

/// Seconds from one bonus ship to the next: 1536 frames at 60 fps.
constexpr float interval = 1536.0f / 60.0f;
constexpr int min_invaders = 8; ///< With fewer invaders than this, no bonus ship comes.

constexpr int sprite_width = 16; ///< How wide the sprite is.
constexpr int sprite_height = 7; ///< How tall the sprite is.
/// How many frames its lights have, side by side in ufo.png.
constexpr int frame_count = 3;

constexpr float top = 40;   ///< The distance from the top of the screen to its top edge.
constexpr float speed = 40; ///< How far it flies per second.

/// Whether the next bonus ship comes from the left. Otherwise, it comes from the right.
///
/// @param shots How many shots the player has fired in this wave.
constexpr bool from_left(int shots) { return shots % 2 != 0; }

/// How many points the bonus ship is worth.
///
/// It looks random, but it only depends on the number of shots. In each wave, the 8th shot is worth
/// the most, and so is every 15th one after that.
///
/// @param shot Which of the player's shots in this wave hit it, counting from 1.
constexpr int points(int shot) {
  constexpr std::array table{100, 50, 50, 100, 150, 100, 100, 50, 300, 100, 100, 100, 50, 150, 100};
  return table[static_cast<std::size_t>(shot) % table.size()];
}

} // namespace invaders::bonus

#endif // BONUS_H_
