#ifndef RENDER_SYSTEM_H_
#define RENDER_SYSTEM_H_

#include "core/system.h"

namespace SDLWrap {
class Renderer;
} // namespace SDLWrap

namespace invaders {

class Coordinator;

/// Draws every entity that has a Transform and a Renderable.
class RenderSystem : public System {
public:
  /// Clears the window, draws every entity, and shows the result.
  ///
  /// @param coordinator Holds the entities' components.
  /// @param renderer Draws to the window.
  void render(Coordinator& coordinator, SDLWrap::Renderer& renderer) const;
};

} // namespace invaders

#endif // RENDER_SYSTEM_H_
