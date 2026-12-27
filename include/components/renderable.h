#ifndef RENDERABLE_H_
#define RENDERABLE_H_

#include <SDL.h>

namespace SDLWrap {
class Texture;
} // namespace SDLWrap

namespace invaders {

/// What RenderSystem needs to draw an entity: which texture, and which part of it.
///
/// The texture isn't owned, so it must outlive every entity that draws it.
struct Renderable {
  const SDLWrap::Texture* texture = nullptr; ///< The image with the sprite. It must be set.
  SDL_Rect source{}; ///< The sprite's rectangle inside the texture, in texture pixels.
};

} // namespace invaders

#endif // RENDERABLE_H_
