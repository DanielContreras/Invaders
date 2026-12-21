#ifndef UTILS_H_
#define UTILS_H_

#include <chrono>

namespace utils {

constexpr int width = 224 * 4;
constexpr int height = 256 * 4;
constexpr int screen_fps = 60;
constexpr auto target_frame_time = std::chrono::nanoseconds(std::chrono::seconds(1)) / screen_fps;
constexpr float max_dt = 0.1f;

} // namespace utils

#endif // UTILS_H_
