#include <chrono>

#include <catch2/catch_test_macros.hpp>

#include "core/frame_stats.h"

using namespace std::chrono_literals;
using invaders::FrameStats;

TEST_CASE("FrameStats reports every frames_per_report frames", "[frame_stats]") {
  FrameStats stats(4);

  REQUIRE_FALSE(stats.add(10ms));
  REQUIRE_FALSE(stats.add(30ms));
  REQUIRE_FALSE(stats.add(20ms));

  const auto report = stats.add(40ms);

  REQUIRE(report);
  REQUIRE(report->average == 25ms);
  REQUIRE(report->worst == 40ms);
}

TEST_CASE("FrameStats starts over after each report", "[frame_stats]") {
  FrameStats stats(2);
  REQUIRE_FALSE(stats.add(150ms));
  REQUIRE(stats.add(150ms));

  REQUIRE_FALSE(stats.add(50ms));
  const auto report = stats.add(50ms);

  REQUIRE(report);
  REQUIRE(report->average == 50ms);
  REQUIRE(report->worst == 50ms);
}
