#ifndef RENDERER_H_
#define RENDERER_H_

#include <SDL.h>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

class Window;
class Texture;

class Renderer {
public:
  Renderer(Window& window, int index, uint32_t flags);

  SDL_Renderer* get_renderer() const;

  Renderer& clear();
  Renderer& copy(const Texture& texture, const SDL_Rect& src, const SDL_Rect& dst);
  Renderer& copy(const Texture& texture);
  Renderer& present();

private:
  UniquePtr<SDL_Renderer, SDL_DestroyRenderer> renderer_;
};

} // namespace SDLWrap

#endif // RENDERER_H_
