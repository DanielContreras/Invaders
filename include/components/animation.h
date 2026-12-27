#ifndef ANIMATION_H_
#define ANIMATION_H_

#include "components/renderable.h"

namespace invaders {

/// Which frame of its animation an entity shows.
///
/// The frames sit side by side in the texture, all the same size, with the first one at the left
/// edge.
struct Animation {
  int frame_count = 1; ///< How many frames the animation has.
  int frame = 0;       ///< The one showing now, counting from 0.
};

/// Shows the next frame, and starts over after the last one.
///
/// It also moves renderable's source rectangle to that frame, which is what changes the picture.
inline void next_frame(Animation& animation, Renderable& renderable) {
  animation.frame = (animation.frame + 1) % animation.frame_count;
  renderable.source.x = animation.frame * renderable.source.w;
}

} // namespace invaders

#endif // ANIMATION_H_
