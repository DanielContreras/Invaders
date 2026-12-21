#ifndef RENDER_SYSTEM_H_
#define RENDER_SYSTEM_H_

#include "core/system.h"

namespace SDLWrap {
class Renderer;
} // namespace SDLWrap

namespace invaders {

class Coordinator;

// Draws every entity that has a Transform and a Renderable
class RenderSystem : public System {
public:
  void render(Coordinator& coordinator, SDLWrap::Renderer& renderer) const;
};

} // namespace invaders

#endif // RENDER_SYSTEM_H_
