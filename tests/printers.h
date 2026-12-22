#ifndef TESTS_PRINTERS_H_
#define TESTS_PRINTERS_H_

#include <format>
#include <string>

#include <catch2/catch_tostring.hpp>

#include "game/input.h"
#include "math/vec2.h"

// Teaches Catch2 how to print our types, so a failed check shows {11, 9.5} instead of {?}.
// Every test file that compares these types must include this header: if one file sees the
// printer and another doesn't, the linker keeps only one version and the output is a toss-up.
template <>
struct Catch::StringMaker<invaders::Vec2> {
  static std::string convert(const invaders::Vec2& v) {
    return std::format("{{{}, {}}}", v.x, v.y);
  }
};

template <>
struct Catch::StringMaker<invaders::InputState> {
  static std::string convert(const invaders::InputState& input) {
    return std::format("{{left {}, right {}, fire {}}}", input.left, input.right, input.fire);
  }
};

#endif // TESTS_PRINTERS_H_
