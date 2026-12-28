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
  LOG_DEBUG("Surface successfully loaded");
}

Surface::Surface(int width, int height)
    : surface_(SDL_CreateRGBSurfaceWithFormat(0, width, height, 32, SDL_PIXELFORMAT_RGBA32)) {
  if (surface_ == nullptr)
    throw Error("SDL_CreateRGBSurfaceWithFormat failed");
}

void Surface::fill(const SDL_Rect& rect, SDL_Color color) {
  const Uint32 pixel = SDL_MapRGBA(surface_->format, color.r, color.g, color.b, color.a);
  if (SDL_FillRect(surface_.get(), &rect, pixel) != 0) {
    LOG_ERROR("Failed to fill a rectangle: {}", SDL_GetError());
  }
}

SDL_Surface* Surface::get_surface() const { return surface_.get(); }

} // namespace SDLWrap
