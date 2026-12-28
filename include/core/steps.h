#ifndef STEPS_H_
#define STEPS_H_

#include <algorithm>
#include <cmath>

namespace invaders {

/// How many equal steps to split a frame into, so that none of them is too long.
///
/// @param frame_time How long the frame took, in seconds.
/// @param max_step The longest that a step can be, in seconds.
/// @return The number of steps, which is at least 1.
inline int step_count(float frame_time, float max_step) {
  return std::max(1, static_cast<int>(std::ceil(frame_time / max_step)));
}

} // namespace invaders

#endif // STEPS_H_
