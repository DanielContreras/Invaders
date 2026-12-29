#ifndef WINDOW_H_
#define WINDOW_H_

#include <SDL.h>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

/// The window the game is shown in.
class Window {
public:
  /// Opens a window.
  ///
  /// @param title The text in the title bar.
  /// @param w How wide the inside of the window is, in pixels.
  /// @param h How tall the inside of the window is, in pixels.
  /// @param flags SDL's window flags, like `SDL_WINDOW_SHOWN`.
  /// @throws Error If the window can't be opened.
  Window(const char* title, int w, int h, uint32_t flags);

  /// The part of the main screen that windows can use, without things like the taskbar.
  ///
  /// @throws Error If SDL can't tell.
  static SDL_Rect get_usable_bounds();

  /// SDL's own window.
  ///
  /// It's only for passing to SDL functions. This object still owns it, so don't free it.
  SDL_Window* get_window() const;

  /// How many times per second the window's screen can show a new picture, or 0 if SDL doesn't
  /// know.
  int get_refresh_rate() const;
  /// How wide the inside of the window is, in pixels.
  int get_width() const;
  /// How tall the inside of the window is, in pixels.
  int get_height() const;

private:
  UniquePtr<SDL_Window, SDL_DestroyWindow> window_;
};

} // namespace SDLWrap

#endif // WINDOW_H_
