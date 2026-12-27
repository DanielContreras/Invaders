#ifndef HUD_H_
#define HUD_H_

#include <format>
#include <string>

namespace invaders {

/// Turns a score into the text on screen, like in the original game: at least four digits, with
/// zeros in front.
inline std::string format_score(int score) { return std::format("{:04}", score); }

} // namespace invaders

#endif // HUD_H_
