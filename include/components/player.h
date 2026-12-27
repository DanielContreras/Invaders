#ifndef PLAYER_H_
#define PLAYER_H_

namespace invaders {

/// Marks the entity the keyboard steers.
struct Player {
  float speed = 0.0f; ///< How fast it moves while a key is held, in window pixels per second.
};

} // namespace invaders

#endif // PLAYER_H_
