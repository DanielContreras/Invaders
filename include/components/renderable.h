#ifndef RENDERABLE_H_
#define RENDERABLE_H_

#include <SDL.h>

namespace SDLWrap {
class Texture;
} // namespace SDLWrap

namespace invaders {

// What the render system needs to draw an entity: which texture, and which part of it
struct Renderable {
  // Not owned: the texture must outlive every entity that draws it
  const SDLWrap::Texture* texture = nullptr;
  // The sprite's rectangle inside the texture, in pixels
  SDL_Rect source{};
};

} // namespace invaders

#endif // RENDERABLE_H_
