#include <cstdlib>
#include <exception>
#include <string>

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

    utils::LTimer fps_timer;
    utils::LTimer cap_timer;
    int counted_frames = 0;
    fps_timer.start();

    while (game.is_running()) {
      cap_timer.start();
      game.handle_events(event);

      // fps calculation
      int avg_fps = static_cast<int>(counted_frames / (fps_timer.get_ticks() / 1000.f));
      if (avg_fps > 2000000)
        avg_fps = 0;

      game.update(0.0f);

      ++counted_frames;

      // If frame finishes early
      int frame_ticks = cap_timer.get_ticks();
      if (frame_ticks < utils::screen_tick_per_frame)
        SDL_Delay(utils::screen_tick_per_frame - frame_ticks);
    }
  } catch (const std::exception& e) {
    LOG_CRITICAL("{}", e.what());
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
