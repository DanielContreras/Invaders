#include "systems/render_system.h"
#include "log.h"

namespace invaders {

void RenderSystem::init() { LOG_DEBUG("Render system initialized"); }

void RenderSystem::update([[maybe_unused]] float dt) { LOG_TRACE("Render system update"); }

} // namespace invaders
