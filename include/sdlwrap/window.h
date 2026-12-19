#ifndef WINDOW_H_
#define WINDOW_H_

#include <SDL.h>

namespace SDLWrap {

class Window {
public:
  Window(const char* title, int w, int h, uint32_t flags);
  ~Window();

  SDL_Window* get_window() const;

  int get_refresh_rate();
  int get_width() const;
  int get_height() const;

private:
  SDL_Window* window_;
};

} // namespace SDLWrap

#endif // WINDOW_H_
