#include "systems/render_system.h"

#include "components/renderable.h"
#include "components/transform.h"
#include "core/coordinator.h"
#include "sdlwrap/renderer.h"

namespace invaders {

void RenderSystem::render(Coordinator& coordinator, SDLWrap::Renderer& renderer) const {
  renderer.clear();

  for (const Entity entity : entities_) {
    const auto& transform = coordinator.get_component<Transform>(entity);
    const auto& renderable = coordinator.get_component<Renderable>(entity);

    // Where on screen, and how big: the sprite's size in the texture times the entity's scale
    const SDL_Rect destination{static_cast<int>(transform.position.x),
                               static_cast<int>(transform.position.y),
                               static_cast<int>(renderable.source.w * transform.scale.x),
                               static_cast<int>(renderable.source.h * transform.scale.y)};

    renderer.copy(*renderable.texture, renderable.source, destination);
  }

  renderer.present();
}

} // namespace invaders
