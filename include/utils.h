#ifndef UTILS_H_
#define UTILS_H_

#include <algorithm>
#include <chrono>

/// The sizes and speeds that the whole game shares.
///
/// The game always draws a picture of width x height pixels, which are called window pixels. If the
/// window has another size, SDL scales the whole picture to it.
namespace utils {

constexpr int original_width = 224;  ///< How wide the original game's screen is, in its pixels.
constexpr int original_height = 256; ///< How tall the original game's screen is, in its pixels.

/// How many window pixels wide and tall one of the original screen's pixels is.
constexpr int pixel_scale = 4;
constexpr int width = original_width * pixel_scale;   ///< How wide the picture is.
constexpr int height = original_height * pixel_scale; ///< How tall the picture is.

/// How many times larger than the original screen the window should start.
///
/// It's a whole number, so all of the original's pixels end up equally large.
///
/// @param usable_width How much room the screen has for windows, in real pixels.
/// @param usable_height The same for the height. The title bar has to fit in it too.
/// @return The largest scale that fits, from 1 to pixel_scale.
constexpr int window_scale(int usable_width, int usable_height) {
  // A bit more than most systems need
  constexpr int title_bar = 40;

  const int fits =
    std::min(usable_width / original_width, (usable_height - title_bar) / original_height);
  return std::clamp(fits, 1, pixel_scale);
}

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
