#ifndef RECT_H_
#define RECT_H_

namespace invaders {

/// A rectangle, from its top-left corner.
///
/// It has no unit of its own: that depends on what uses it.
struct Rect {
  float x = 0.0f;      ///< The left edge.
  float y = 0.0f;      ///< The top edge. y grows downwards.
  float width = 0.0f;  ///< From the left edge to the right one.
  float height = 0.0f; ///< From the top edge to the bottom one.
};

/// Whether two rectangles share any area. Only touching at an edge doesn't count.
constexpr bool overlaps(const Rect& a, const Rect& b) {
  return a.x < b.x + b.width && b.x < a.x + a.width && //
         a.y < b.y + b.height && b.y < a.y + a.height;
}

} // namespace invaders

#endif // RECT_H_
