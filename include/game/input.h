#ifndef INPUT_H_
#define INPUT_H_

#include <SDL.h>

namespace invaders {

/// The game actions held down this frame.
struct InputState {
  bool left = false;  ///< Move left.
  bool right = false; ///< Move right.
  bool fire = false;  ///< Shoot.

  /// Whether both have exactly the same actions held down.
  bool operator==(const InputState&) const = default;
};

/// Turns the keyboard's state into game actions: the arrow keys or A/D move, and Space fires.
///
/// It goes by where the keys are, not by their letters, so A/D stay in the same place on any
/// keyboard layout.
///
/// @param keys The keyboard's state, from SDL_GetKeyboardState.
inline InputState read_input(const Uint8* keys) {
  return InputState{
    .left = keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A],
    .right = keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D],
    .fire = keys[SDL_SCANCODE_SPACE] != 0,
  };
}

} // namespace invaders

#endif // INPUT_H_
