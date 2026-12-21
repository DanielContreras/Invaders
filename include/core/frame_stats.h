#ifndef FRAME_STATS_H_
#define FRAME_STATS_H_

#include <algorithm>
#include <chrono>
#include <optional>

namespace invaders {

// Collects durations, one per frame, and every frames_per_report frames hands back their
// average and worst
class FrameStats {
public:
  // Milliseconds as a double, so 16.7 ms doesn't get rounded to 16
  using Duration = std::chrono::duration<double, std::milli>;

  struct Report {
    Duration average;
    Duration worst;
  };

  explicit FrameStats(int frames_per_report) : frames_per_report_(frames_per_report) {}

  // Records one frame. Returns a report every frames_per_report frames, otherwise nothing
  std::optional<Report> add(Duration frame_time) {
    total_ += frame_time;
    worst_ = std::max(worst_, frame_time);
    ++frames_;

    if (frames_ < frames_per_report_) {
      return std::nullopt;
    }

    const Report report{total_ / frames_, worst_};
    total_ = Duration::zero();
    worst_ = Duration::zero();
    frames_ = 0;
    return report;
  }

private:
  int frames_per_report_;
  Duration total_{};
  Duration worst_{};
  int frames_ = 0;
};

} // namespace invaders

#endif // FRAME_STATS_H_
