#include "sdlwrap/renderer.h"

#include "log.h"
#include "sdlwrap/error.h"
#include "sdlwrap/texture.h"
#include "sdlwrap/window.h"

namespace SDLWrap {

Renderer::Renderer(Window& window, int index, uint32_t flags)
    : renderer_(SDL_CreateRenderer(window.get_window(), index, flags)) {
  if (renderer_ == nullptr)
    throw Error("SDL_CreateRenderer failed");
  LOG_DEBUG("Renderer successfully initialized");
}

SDL_Renderer* Renderer::get_renderer() const { return renderer_.get(); }

void Renderer::set_logical_size(int width, int height) {
  if (SDL_RenderSetLogicalSize(renderer_.get(), width, height) != 0)
    throw Error("SDL_RenderSetLogicalSize failed");

  // Scaling every sprite by itself can show a bit of the sprite next to it in its texture. So
  // everything is drawn on this texture at full size, and present() scales the finished picture
  picture_.reset(SDL_CreateTexture(renderer_.get(), SDL_PIXELFORMAT_ARGB8888,
                                   SDL_TEXTUREACCESS_TARGET, width, height));
  if (picture_ == nullptr)
    throw Error("SDL_CreateTexture failed");
  if (SDL_SetRenderTarget(renderer_.get(), picture_.get()) != 0)
    throw Error("SDL_SetRenderTarget failed");
}

Renderer& Renderer::clear() {
  SDL_RenderClear(renderer_.get());
  return *this;
}

Renderer& Renderer::copy(const Texture& texture, const SDL_Rect& src, const SDL_Rect& dst) {
  if (SDL_RenderCopy(renderer_.get(), texture.get_texture(), &src, &dst) != 0) {
    LOG_ERROR("Failed to render. Error: {}", SDL_GetError());
    // TODO: Should throw an exception here and not allow application to continue running
  }
  return *this;
}

Renderer& Renderer::copy(const Texture& texture) {
  if (SDL_RenderCopy(renderer_.get(), texture.get_texture(), nullptr, nullptr) != 0) {
    LOG_ERROR("Failed to render. Error: {}", SDL_GetError());
    // TODO: Should throw an exception here and not allow application to continue running
  }
  return *this;
}

Renderer& Renderer::present() {
  if (picture_ == nullptr) {
    SDL_RenderPresent(renderer_.get());
    return *this;
  }

  // Without a target, SDL draws in the window. Clearing it also makes the bars black
  SDL_SetRenderTarget(renderer_.get(), nullptr);
  SDL_RenderClear(renderer_.get());
  SDL_RenderCopy(renderer_.get(), picture_.get(), nullptr, nullptr);
  SDL_RenderPresent(renderer_.get());
  // The next frame is drawn on the picture again
  SDL_SetRenderTarget(renderer_.get(), picture_.get());
  return *this;
}

} // namespace SDLWrap
