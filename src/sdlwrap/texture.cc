#include "sdlwrap/texture.h"

#include <SDL_image.h>

#include "log.h"
#include "sdlwrap/font.h"
#include "sdlwrap/renderer.h"
#include "sdlwrap/surface.h"

namespace SDLWrap {

Texture::Texture(Renderer& renderer, const std::string& path) { load_from_file(renderer, path); }

Texture::Texture(Renderer& renderer, const Surface& surface) {
  create_from_surface(renderer, surface);
}

Texture& Texture::load_from_file(Renderer& renderer, const std::string& path) {
  // reset() frees the texture we held before, if any
  texture_.reset(IMG_LoadTexture(renderer.get_renderer(), path.c_str()));
  if (texture_ == nullptr) {
    CORE_CRITICAL("Failed to load texture {}. Error: {}", path, IMG_GetError());
    // TODO: Should throw an exception here and not allow application to continue running
    return *this;
  }
  CORE_DEBUG("Texture successfully initialized");
  return *this;
}

Texture& Texture::create_from_surface(Renderer& renderer, const Surface& surface) {
  texture_.reset(SDL_CreateTextureFromSurface(renderer.get_renderer(), surface.get_surface()));
  if (texture_ == nullptr) {
    CORE_CRITICAL("Failed to load texture. Error: {}", SDL_GetError());
    // TODO: Should throw an exception here and not allow application to continue running
    return *this;
  }
  CORE_DEBUG("Texture successfully initialized");
  return *this;
}

Texture& Texture::update_text(Renderer& renderer, Font& font, const std::string& text,
                              SDL_Color color) {
  return create_from_surface(renderer, font.render_text_solid(text, color));
}

void Texture::destroy() {
  texture_.reset();
  CORE_DEBUG("Texture destroyed");
}

SDL_Texture* Texture::get_texture() const { return texture_.get(); }

int Texture::get_width() const {
  int width = 0;
  if (SDL_QueryTexture(texture_.get(), nullptr, nullptr, &width, nullptr) != 0) {
    CORE_ERROR("Failed to get width of texture");
  }
  return width;
}

int Texture::get_height() const {
  int height = 0;
  if (SDL_QueryTexture(texture_.get(), nullptr, nullptr, nullptr, &height) != 0) {
    CORE_ERROR("Failed to get height of texture");
  }
  return height;
}

} // namespace SDLWrap
