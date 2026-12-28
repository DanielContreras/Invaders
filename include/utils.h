#ifndef UTILS_H_
#define UTILS_H_

#include <chrono>

/// The sizes and speeds that the whole game shares.
namespace utils {

/// How many window pixels wide and tall one of the original screen's pixels is.
constexpr int pixel_scale = 4;
constexpr int width = 224 * pixel_scale;  ///< How wide the window is, in window pixels.
constexpr int height = 256 * pixel_scale; ///< How tall the window is, in window pixels.

constexpr int screen_fps = 60; ///< How many frames the game shows per second.
/// How long one frame lasts at screen_fps.
constexpr auto target_frame_time = std::chrono::nanoseconds(std::chrono::seconds(1)) / screen_fps;

/// The most time that the game moves forward in one frame, in seconds.
///
/// After a long pause, this keeps everything from jumping forward at once.
constexpr float max_dt = 0.1f;
/// The longest time that Game::update() is ever given, in seconds. Longer frames are split.
///
/// In this time, the player's bullet moves 19.2 window pixels. It's 16 tall itself, so it can't
/// skip anything that is at least one of the original screen's pixels tall.
constexpr float max_step = 0.02f;

} // namespace utils

#endif // UTILS_H_
