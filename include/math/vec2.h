#ifndef VEC2_H_
#define VEC2_H_

#include <cmath>

namespace invaders {

// A 2D vector for positions, velocities and forces
struct Vec2 {
  float x = 0.0f;
  float y = 0.0f;

  constexpr Vec2& operator+=(Vec2 other) {
    x += other.x;
    y += other.y;
    return *this;
  }

  constexpr Vec2& operator-=(Vec2 other) {
    x -= other.x;
    y -= other.y;
    return *this;
  }

  constexpr Vec2& operator*=(float scalar) {
    x *= scalar;
    y *= scalar;
    return *this;
  }

  // Compares every member, so Vec2{1, 2} == Vec2{1, 2}
  constexpr bool operator==(const Vec2&) const = default;
};

constexpr Vec2 operator+(Vec2 a, Vec2 b) { return a += b; }
constexpr Vec2 operator-(Vec2 a, Vec2 b) { return a -= b; }
constexpr Vec2 operator*(Vec2 v, float scalar) { return v *= scalar; }
constexpr Vec2 operator*(float scalar, Vec2 v) { return v *= scalar; }

inline float length(Vec2 v) { return std::sqrt(v.x * v.x + v.y * v.y); }

} // namespace invaders

#endif // VEC2_H_
