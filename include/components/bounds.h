#ifndef BOUNDS_H_
#define BOUNDS_H_

namespace invaders {

// The range an entity's position.x has to stay in. A position is the sprite's top-left corner,
// so max_x has to leave room for the sprite's width
struct Bounds {
  float min_x = 0.0f;
  float max_x = 0.0f;
};

} // namespace invaders

#endif // BOUNDS_H_
