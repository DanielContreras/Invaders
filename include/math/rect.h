#ifndef RECT_H_
#define RECT_H_

namespace invaders {

// A rectangle, from its top-left corner
struct Rect {
  float x = 0.0f;
  float y = 0.0f;
  float width = 0.0f;
  float height = 0.0f;
};

// Whether two rectangles share any area. Only touching at an edge doesn't count
constexpr bool overlaps(const Rect& a, const Rect& b) {
  return a.x < b.x + b.width && b.x < a.x + a.width && //
         a.y < b.y + b.height && b.y < a.y + a.height;
}

} // namespace invaders

#endif // RECT_H_
