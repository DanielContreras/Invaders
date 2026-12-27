#ifndef LIFETIME_H_
#define LIFETIME_H_

namespace invaders {

/// Destroys an entity after a while.
///
/// LifetimeSystem does the counting. The explosions use it.
struct Lifetime {
  float seconds_left = 0.0f; ///< How long the entity still has.
};

} // namespace invaders

#endif // LIFETIME_H_
