#ifndef LIFETIME_H_
#define LIFETIME_H_

namespace invaders {

// Destroys an entity after a while
struct Lifetime {
  float seconds_left = 0.0f;
};

} // namespace invaders

#endif // LIFETIME_H_
