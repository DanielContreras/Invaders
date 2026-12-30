#ifndef FLEET_SYSTEM_H_
#define FLEET_SYSTEM_H_

#include "core/system.h"
#include "utils.h"

namespace invaders {

class Coordinator;

/// Marches every entity with an Invader, an Animation, a Transform and a Renderable as one fleet.
///
/// Every step also shows the next frame, which makes them walk.
class FleetSystem : public System {
public:
  /// How far the fleet moves sideways in one step, in window pixels.
  static constexpr float step_size = 2 * utils::pixel_scale;
  /// How far it moves down when it turns around, in window pixels.
  static constexpr float drop_size = 8 * utils::pixel_scale;

  /// Takes a step if it's time for one, or several after a long frame.
  ///
  /// @param coordinator Holds the invaders' components.
  /// @param dt The time since the last update, in seconds.
  void update(Coordinator& coordinator, float dt);

  /// Gets ready for a new fleet, which starts by marching to the right.
  void reset();

  /// How many seconds there are between two steps.
  ///
  /// Fewer invaders means less time, so the fleet speeds up.
  float step_interval() const;

  /// Whether any invader's bottom edge is below a height.
  ///
  /// @param coordinator Holds the invaders' components.
  /// @param y The height to check, in window pixels.
  bool reached(Coordinator& coordinator, float y) const;

private:
  void step(Coordinator& coordinator);

  // 1 for right, -1 for left
  float direction_ = 1.0f;
  // Seconds since the last step
  float elapsed_ = 0.0f;
};

} // namespace invaders

#endif // FLEET_SYSTEM_H_
