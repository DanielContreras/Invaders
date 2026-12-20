#ifndef WINDOW_H_
#define WINDOW_H_

#include <SDL.h>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

class Window {
public:
  Window(const char* title, int w, int h, uint32_t flags);

  SDL_Window* get_window() const;

  int get_refresh_rate() const;
  int get_width() const;
  int get_height() const;

private:
  UniquePtr<SDL_Window, SDL_DestroyWindow> window_;
};

} // namespace SDLWrap

#endif // WINDOW_H_
