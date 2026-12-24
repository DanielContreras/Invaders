#ifndef PLAYER_H_
#define PLAYER_H_

namespace invaders {

// Marks the entity the keyboard steers
struct Player {
  // How fast it moves while a key is held, in pixels per second
  float speed = 0.0f;
};

} // namespace invaders

#endif // PLAYER_H_
