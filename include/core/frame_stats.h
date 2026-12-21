#ifndef FRAME_STATS_H_
#define FRAME_STATS_H_

#include <algorithm>
#include <chrono>
#include <optional>

namespace invaders {

// Collects frame times and, once per report interval, hands back their average and worst
class FrameStats {
public:
  // Milliseconds as a double, so 16.7 ms doesn't get rounded to 16
  using Duration = std::chrono::duration<double, std::milli>;

  struct Report {
    Duration average;
    Duration worst;
  };

  explicit FrameStats(Duration report_interval = std::chrono::seconds(1))
      : report_interval_(report_interval) {}

  // Records one frame. Returns a report when report_interval has passed, otherwise nothing
  std::optional<Report> add(Duration frame_time) {
    total_ += frame_time;
    worst_ = std::max(worst_, frame_time);
    ++frames_;

    if (total_ < report_interval_) {
      return std::nullopt;
    }

    const Report report{total_ / frames_, worst_};
    total_ = Duration::zero();
    worst_ = Duration::zero();
    frames_ = 0;
    return report;
  }

private:
  Duration report_interval_;
  Duration total_{};
  Duration worst_{};
  int frames_ = 0;
};

} // namespace invaders

#endif // FRAME_STATS_H_
