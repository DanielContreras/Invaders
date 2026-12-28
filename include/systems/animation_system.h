#ifndef ANIMATION_SYSTEM_H_
#define ANIMATION_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;

/// Plays the animation of every entity with an Animation, a FrameTimer and a Renderable.
class AnimationSystem : public System {
public:
  /// Shows the next frame of each animation whose time is up.
  ///
  /// @param coordinator Holds the entities' components.
  /// @param dt The time since the last update, in seconds.
  void update(Coordinator& coordinator, float dt) const;
};

} // namespace invaders

#endif // ANIMATION_SYSTEM_H_
