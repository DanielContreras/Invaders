#include "sdlwrap/surface.h"

#include <SDL_image.h>

#include <cassert>

#include "log.h"
#include "sdlwrap/error.h"

namespace SDLWrap {

Surface::Surface(SDL_Surface* surface) : surface_(surface) { assert(surface); }

Surface::Surface(const std::string& path) : surface_(IMG_Load(path.c_str())) {
  if (surface_ == nullptr)
    throw Error("IMG_Load failed for " + path);
  CORE_DEBUG("Surface successfully loaded");
}

SDL_Surface* Surface::get_surface() const { return surface_.get(); }

} // namespace SDLWrap
