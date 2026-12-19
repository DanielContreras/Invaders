#include "sdlwrap/sdl.h"

#include <SDL.h>
#include <SDL_ttf.h>

#include "log.h"
#include "sdlwrap/error.h"

namespace SDLWrap {

SDL::SDL(uint32_t flags) {
  if (SDL_Init(flags) != 0)
    throw Error("SDL_Init failed");
  CORE_DEBUG("SDL successfully initialized");
}

SDL::~SDL() {
  if (TTF_WasInit()) {
    TTF_Quit();
    CORE_DEBUG("SDL_TTF successfully destroyed");
  }
  SDL_Quit();
  CORE_DEBUG("SDL successfully destroyed");
}

void SDL::init_TTF() {
  if (TTF_Init() != 0)
    throw Error("TTF_Init failed");
  CORE_DEBUG("SDL_TTF successfully initialized");
}

void SDL::init_subsystems(uint32_t flags) {
  if (SDL_InitSubSystem(flags) != 0)
    throw Error("SDL_InitSubSystem failed");
  CORE_DEBUG("SDL has successfully initialized its subsystems");
}

void SDL::quit_subsystems(uint32_t flags) {
  SDL_QuitSubSystem(flags);
  CORE_DEBUG("SDL has successfully destroyed the subsystems");
}

} // namespace SDLWrap
