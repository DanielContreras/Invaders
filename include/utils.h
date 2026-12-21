#ifndef UTILS_H_
#define UTILS_H_

#include <chrono>

namespace utils {

// The original screen is 224x256 pixels; each of its pixels is drawn as a pixel_scale-sized square
constexpr int pixel_scale = 4;
constexpr int width = 224 * pixel_scale;
constexpr int height = 256 * pixel_scale;

constexpr int screen_fps = 60;
// How long one frame lasts at screen_fps: about 16.7 ms
constexpr auto target_frame_time = std::chrono::nanoseconds(std::chrono::seconds(1)) / screen_fps;

// The largest time step update() is given, in seconds
constexpr float max_dt = 0.1f;

} // namespace utils

#endif // UTILS_H_
