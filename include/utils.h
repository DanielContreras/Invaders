#ifndef UTILS_H_
#define UTILS_H_

#include <SDL.h>

namespace utils {

constexpr int width = 224 * 4;
constexpr int height = 256 * 4;
constexpr int screen_fps = 60;
constexpr int screen_tick_per_frame = 1000 / screen_fps;

class LTimer {
public:
  LTimer();

  void start();
  void stop();
  void pause();
  void unpause();

  uint32_t get_ticks() const;

  bool is_started() const;
  bool is_paused() const;

private:
  uint32_t start_ticks_;
  uint32_t paused_ticks_;
  bool paused_;
  bool started_;
};

} // namespace utils

#endif // UTILS_H_
