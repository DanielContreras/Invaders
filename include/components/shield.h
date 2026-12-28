#ifndef SHIELD_H_
#define SHIELD_H_

#include <array>

namespace invaders {

/// What's left of a shield. Bullets and invaders take pixels away from it.
///
/// The functions in game/shields.h create it and damage it.
struct Shield {
  static constexpr int width = 22;  ///< How wide a shield is, in the original screen's pixels.
  static constexpr int height = 16; ///< How tall a shield is, in the original screen's pixels.

  /// Whether each pixel is still there, as pixels[y][x].
  std::array<std::array<bool, width>, height> pixels{};
};

} // namespace invaders

#endif // SHIELD_H_
