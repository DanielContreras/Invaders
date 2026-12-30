#ifndef SOUNDS_H_
#define SOUNDS_H_

#include <array>

#include "game/march.h"
#include "sdlwrap/chunk.h"

namespace SDLWrap {
class Mixer;
} // namespace SDLWrap

namespace invaders {

/// The game's sound effects.
///
/// Different sounds can play at the same time. One that's still playing starts over.
class Sounds {
public:
  /// Loads all the sounds.
  ///
  /// @param mixer Plays the sounds. It isn't owned, so it must outlive this object.
  /// @throws SDLWrap::Error If a sound can't be loaded.
  explicit Sounds(SDLWrap::Mixer& mixer);

  void shoot();          ///< The player shoots.
  void hit_invader();    ///< An invader is hit.
  void hit_bonus_ship(); ///< The bonus ship is hit.
  void explode_ship();   ///< The player's ship explodes.
  /// One note of the invaders' marching beat.
  ///
  /// @param note Which one, from 0 to March::note_count - 1.
  void march(int note);
  /// Starts or stops the bonus ship's hum. It's fine to call this every frame.
  ///
  /// @param on Whether it should be playing. It repeats until this is false.
  void hum(bool on);

private:
  // Not owned: main() creates the mixer before the game and destroys it after
  SDLWrap::Mixer& mixer_;
  SDLWrap::Chunk shoot_;
  SDLWrap::Chunk invader_hit_;
  SDLWrap::Chunk bonus_ship_hit_;
  SDLWrap::Chunk ship_explosion_;
  std::array<SDLWrap::Chunk, March::note_count> march_;
  SDLWrap::Chunk hum_;
  bool is_humming_ = false;
};

} // namespace invaders

#endif // SOUNDS_H_
