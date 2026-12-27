#ifndef FRAME_STATS_H_
#define FRAME_STATS_H_

#include <algorithm>
#include <chrono>
#include <optional>

namespace invaders {

/// Measures how long frames take, and regularly reports the average and the worst.
class FrameStats {
public:
  /// Milliseconds as a double, so 16.7 ms doesn't get rounded to 16.
  using Duration = std::chrono::duration<double, std::milli>;

  /// What the frames since the last report were like.
  struct Report {
    /// The average time of a frame.
    Duration average;
    /// The time of the slowest frame.
    Duration worst;
  };

  /// Starts with no frames recorded.
  ///
  /// @param frames_per_report How many frames each report covers.
  explicit FrameStats(int frames_per_report) : frames_per_report_(frames_per_report) {}

  /// Records one frame.
  ///
  /// @param frame_time How long the frame took.
  /// @return A report if this frame completes one, otherwise nothing.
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
