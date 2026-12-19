#include "sdlwrap/window.h"

#include "log.h"

namespace SDLWrap {

Window::Window(const char* title, int w, int h, uint32_t flags)
    : window_(
        SDL_CreateWindow(title, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, w, h, flags)) {
  if (window_ == nullptr) {
    CORE_CRITICAL("Window failed to init. Error {}", SDL_GetError());
    // TODO: Should throw an exception here and not allow application to continue running
    return;
  }
  CORE_DEBUG("Window successfully initialized");
}

SDL_Window* Window::get_window() const { return window_.get(); }

int Window::get_width() const {
  int width;
  SDL_GetWindowSize(window_.get(), &width, nullptr);
  return width;
}

int Window::get_height() const {
  int height;
  SDL_GetWindowSize(window_.get(), nullptr, &height);
  return height;
}

int Window::get_refresh_rate() {
  int display_index = SDL_GetWindowDisplayIndex(window_.get());

  SDL_DisplayMode mode;
  SDL_GetDisplayMode(display_index, 0, &mode);
  return mode.refresh_rate;
}

} // namespace SDLWrap
