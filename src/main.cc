#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <exception>
#include <thread>

#include "core/frame_stats.h"
#include "game/game.h"
#include "log.h"
#include "sdlwrap/sdlwrap.h"
#include "utils.h"

int main(int /*argc*/, char* /*argv*/[]) {
  logging::init();
  try {
    SDLWrap::SDL sdl(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    sdl.init_TTF();
    SDLWrap::Window window("Space Invaders", utils::width, utils::height, SDL_WINDOW_SHOWN);
    LOG_INFO("Window refresh rate: {}", window.get_refresh_rate());
    SDLWrap::Renderer renderer(window, -1, SDL_RENDERER_ACCELERATED);

    invaders::Game game;
    game.init();

    SDL_Event event;

    // steady_clock never jumps backwards, unlike the wall clock, so it's the one to time frames
    // with
    using Clock = std::chrono::steady_clock;
    invaders::FrameStats frame_stats;
    auto previous = Clock::now();

    while (game.is_running()) {
      const auto frame_start = Clock::now();
      const auto frame_time = frame_start - previous;
      previous = frame_start;

      game.handle_events(event);

      // Seconds since the last frame, capped so a long pause (a breakpoint, dragging the
      // window) doesn't make everything jump forward at once
      const float dt = std::min(std::chrono::duration<float>(frame_time).count(), utils::max_dt);
      game.update(dt);

      if (const auto report = frame_stats.add(frame_time)) {
        LOG_DEBUG("Frame time: average {:.2f} ms, worst {:.2f} ms", report->average.count(),
                  report->worst.count());
      }

      // Sleep for whatever is left of this frame, so the loop doesn't keep a CPU core at 100%
      std::this_thread::sleep_until(frame_start + utils::target_frame_time);
    }

  } catch (const std::exception& e) {
    LOG_CRITICAL("{}", e.what());
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
