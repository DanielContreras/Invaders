#include "sdlwrap/renderer.h"

#include "log.h"
#include "sdlwrap/texture.h"
#include "sdlwrap/window.h"

namespace SDLWrap {

Renderer::Renderer(Window& window, int index, uint32_t flags)
    : renderer_(SDL_CreateRenderer(window.get_window(), index, flags)) {
  if (renderer_ == nullptr) {
    CORE_CRITICAL("Renderer failed to init. Error {}", SDL_GetError());
    // TODO: Should throw an exception here and not allow application to continue running
    return;
  }
  CORE_DEBUG("Renderer successfully initialized");
}

SDL_Renderer* Renderer::get_renderer() const { return renderer_.get(); }

Renderer& Renderer::clear() {
  SDL_RenderClear(renderer_.get());
  return *this;
}

Renderer& Renderer::copy(Texture& texture, const SDL_Rect& src, const SDL_Rect& dst) {
  if (SDL_RenderCopy(renderer_.get(), texture.get_texture(), &src, &dst) != 0) {
    CORE_CRITICAL("Failed to render. Error: {}", SDL_GetError());
    // TODO: Should throw an exception here and not allow application to continue running
  }
  return *this;
}

Renderer& Renderer::copy(Texture& texture) {
  if (SDL_RenderCopy(renderer_.get(), texture.get_texture(), nullptr, nullptr) != 0) {
    CORE_CRITICAL("Failed to render. Error: {}", SDL_GetError());
    // TODO: Should throw an exception here and not allow application to continue running
  }
  return *this;
}

Renderer& Renderer::present() {
  SDL_RenderPresent(renderer_.get());
  return *this;
}

} // namespace SDLWrap
