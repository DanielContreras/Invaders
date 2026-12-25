#ifndef FRAME_TIMER_H_
#define FRAME_TIMER_H_

namespace invaders {

// Makes an entity's Animation play by itself. The invaders don't have one, because their frame
// changes when the fleet steps
struct FrameTimer {
  float seconds_per_frame = 0.1f;
  // Seconds since the last change
  float elapsed = 0.0f;
};

} // namespace invaders

#endif // FRAME_TIMER_H_
