#ifndef INPUT_H_
#define INPUT_H_

#include <SDL.h>

namespace invaders {

// The game actions held down this frame
struct InputState {
  bool left = false;
  bool right = false;
  bool fire = false;

  bool operator==(const InputState&) const = default;
};

// Turns SDL's keyboard state (from SDL_GetKeyboardState) into game actions: the arrow keys or
// A/D move, and Space fires. Scancodes name physical keys, so A/D stay in the same place on
// any keyboard layout.
inline InputState read_input(const Uint8* keys) {
  return InputState{
    .left = keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A],
    .right = keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D],
    .fire = keys[SDL_SCANCODE_SPACE] != 0,
  };
}

} // namespace invaders

#endif // INPUT_H_
