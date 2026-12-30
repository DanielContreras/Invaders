#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <exception>
#include <thread>

#include "core/frame_stats.h"
#include "core/steps.h"
#include "game/game.h"
#include "log.h"
#include "sdlwrap/sdlwrap.h"
#include "utils.h"

int main(int /*argc*/, char* /*argv*/[]) {
  logging::init();
  try {
    SDLWrap::SDL sdl(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    sdl.init_TTF();

    // Start as large as the screen allows. After that, the player can resize the window
    const SDL_Rect screen = SDLWrap::Window::get_usable_bounds();
    const int scale = utils::window_scale(screen.w, screen.h);
    SDLWrap::Window window("Space Invaders", utils::original_width * scale,
                           utils::original_height * scale, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    LOG_INFO("Room on the screen: {} x {}, window scale: {}", screen.w, screen.h, scale);
    LOG_INFO("Window refresh rate: {}", window.get_refresh_rate());
    SDLWrap::Renderer renderer(window, -1, SDL_RENDERER_ACCELERATED);
    // The game always draws the same picture, and SDL scales it to the window
    renderer.set_logical_size(utils::width, utils::height);

    // 1024 samples are 23 milliseconds, so a sound starts practically right away
    SDLWrap::Mixer mixer(44100, AUDIO_S16SYS, 2, 1024);

    invaders::Game game(renderer, mixer);
    game.init();

    SDL_Event event;

    // steady_clock never jumps backwards, unlike the wall clock, so it's the one to time frames
    // with
    using Clock = std::chrono::steady_clock;
    // Both report on the same frame, about once a second
    invaders::FrameStats frame_stats(utils::screen_fps);
    invaders::FrameStats work_stats(utils::screen_fps);
    auto previous = Clock::now();

    while (game.is_running()) {
      const auto frame_start = Clock::now();
      const auto frame_time = frame_start - previous;
      previous = frame_start;

      game.handle_events(event);

      // Seconds since the last frame, capped so a long pause (a breakpoint, dragging the
      // window) doesn't make everything jump forward at once
      const float dt = std::min(std::chrono::duration<float>(frame_time).count(), utils::max_dt);

      // Hits are only noticed where things end up, so a slow frame is split into short steps.
      // Otherwise a bullet could move past something without touching it
      const int steps = invaders::step_count(dt, utils::max_step);
      for (int i = 0; i < steps; ++i) {
        game.update(dt / static_cast<float>(steps));
      }
      game.render();

      // Frame time includes the sleep below, so it shows the frame rate. Work time stops here,
      // so it shows what the frame actually cost
      const auto work_time = Clock::now() - frame_start;
      const auto frame_report = frame_stats.add(frame_time);
      const auto work_report = work_stats.add(work_time);
      if (frame_report && work_report) {
        LOG_DEBUG("Frame {:.2f} ms (worst {:.2f}), work {:.3f} ms (worst {:.3f})",
                  frame_report->average.count(), frame_report->worst.count(),
                  work_report->average.count(), work_report->worst.count());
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
