#ifndef SURFACE_H_
#define SURFACE_H_

#include <SDL.h>

#include <string>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

class Surface {
public:
  // Takes ownership of the surface and frees it when done
  explicit Surface(SDL_Surface* surface);
  explicit Surface(const std::string& path);

  SDL_Surface* get_surface() const;

private:
  UniquePtr<SDL_Surface, SDL_FreeSurface> surface_;
};

} // namespace SDLWrap

#endif // SURFACE_H_
