#ifndef VEC2_H_
#define VEC2_H_

#include <cmath>

namespace invaders {

/// A 2D vector, for things like positions, velocities and scales.
struct Vec2 {
  float x = 0.0f; ///< The horizontal part. It grows to the right.
  float y = 0.0f; ///< The vertical part. It grows downwards, like on the screen.

  /// Adds another vector to this one.
  constexpr Vec2& operator+=(Vec2 other) {
    x += other.x;
    y += other.y;
    return *this;
  }

  /// Subtracts another vector from this one.
  constexpr Vec2& operator-=(Vec2 other) {
    x -= other.x;
    y -= other.y;
    return *this;
  }

  /// Makes this vector longer or shorter, without turning it unless the number is negative.
  constexpr Vec2& operator*=(float scalar) {
    x *= scalar;
    y *= scalar;
    return *this;
  }

  /// Whether both vectors have exactly the same x and y.
  constexpr bool operator==(const Vec2&) const = default;
};

/// Adds two vectors.
constexpr Vec2 operator+(Vec2 a, Vec2 b) { return a += b; }
/// Subtracts the second vector from the first.
constexpr Vec2 operator-(Vec2 a, Vec2 b) { return a -= b; }
/// Multiplies both parts of a vector by a number.
constexpr Vec2 operator*(Vec2 v, float scalar) { return v *= scalar; }
/// Multiplies both parts of a vector by a number.
constexpr Vec2 operator*(float scalar, Vec2 v) { return v *= scalar; }

/// How long a vector is. For a velocity, that's the speed.
inline float length(Vec2 v) { return std::sqrt(v.x * v.x + v.y * v.y); }

} // namespace invaders

#endif // VEC2_H_
