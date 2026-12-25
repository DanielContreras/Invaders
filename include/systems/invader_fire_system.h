#ifndef INVADER_FIRE_SYSTEM_H_
#define INVADER_FIRE_SYSTEM_H_

#include <optional>
#include <random>
#include <vector>

#include "core/system.h"

namespace invaders {

class Coordinator;

// Decides when the invaders shoot, and which one does. Works on every entity with an Invader and
// a Transform
class InvaderFireSystem : public System {
public:
  // Seconds between two shots
  static constexpr float interval = 1.0f;

  // The invader that shoots this frame, or nothing if it isn't time yet or none are left. dt is
  // the time since the last frame, in seconds
  std::optional<Entity> update(Coordinator& coordinator, float dt);

  // The lowest invader of each column. The others would hit the ones below them
  std::vector<Entity> lowest_invaders(Coordinator& coordinator) const;

private:
  // Seconds since the last shot
  float elapsed_ = 0.0f;
  // Starts from a different number each time the game runs, so the shots aren't always the same
  std::mt19937 random_{std::random_device{}()};
};

} // namespace invaders

#endif // INVADER_FIRE_SYSTEM_H_
