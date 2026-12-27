#ifndef SURFACE_H_
#define SURFACE_H_

#include <SDL.h>

#include <string>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

/// An image in normal memory.
///
/// Drawing one takes a Texture, which is in the graphics card's memory.
class Surface {
public:
  /// Takes over a surface that SDL created, and frees it when done.
  ///
  /// @param surface The surface, which can't be null.
  explicit Surface(SDL_Surface* surface);
  /// Loads an image file.
  ///
  /// @param path The file, relative to the folder the game runs from.
  /// @throws Error If the file can't be loaded.
  explicit Surface(const std::string& path);

  /// SDL's own surface.
  ///
  /// It's only for passing to SDL functions. This object still owns it, so don't free it.
  SDL_Surface* get_surface() const;

private:
  UniquePtr<SDL_Surface, SDL_FreeSurface> surface_;
};

} // namespace SDLWrap

#endif // SURFACE_H_
