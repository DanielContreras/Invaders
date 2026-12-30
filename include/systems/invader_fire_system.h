#ifndef INVADER_FIRE_SYSTEM_H_
#define INVADER_FIRE_SYSTEM_H_

#include <optional>
#include <random>
#include <vector>

#include "core/system.h"

namespace invaders {

class Coordinator;

/// Decides when the invaders shoot, and which one does.
///
/// It works on every entity with an Invader and a Transform. It doesn't create the bullet: that's
/// up to the caller.
class InvaderFireSystem : public System {
public:
  /// Seconds between two shots.
  static constexpr float interval = 1.0f;

  /// Picks an invader if it's time for a shot.
  ///
  /// @param coordinator Holds the invaders' components.
  /// @param dt The time since the last update, in seconds.
  /// @return The invader that shoots this frame, or nothing if it isn't time yet or none are left.
  std::optional<Entity> update(Coordinator& coordinator, float dt);

  /// Starts the wait for the next shot over, so that a new wave doesn't shoot right away.
  void reset();

  /// Finds the invaders that can shoot: the lowest one of each column.
  ///
  /// The others would hit the ones below them.
  std::vector<Entity> lowest_invaders(Coordinator& coordinator) const;

private:
  // Seconds since the last shot
  float elapsed_ = 0.0f;
  // Starts from a different number each time the game runs, so the shots aren't always the same
  std::mt19937 random_{std::random_device{}()};
};

} // namespace invaders

#endif // INVADER_FIRE_SYSTEM_H_
