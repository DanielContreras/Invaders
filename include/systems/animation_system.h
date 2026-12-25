#ifndef ANIMATION_SYSTEM_H_
#define ANIMATION_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;

// Plays the animation of every entity with an Animation, a FrameTimer and a Renderable
class AnimationSystem : public System {
public:
  // dt is the time since the last frame, in seconds
  void update(Coordinator& coordinator, float dt) const;
};

} // namespace invaders

#endif // ANIMATION_SYSTEM_H_
