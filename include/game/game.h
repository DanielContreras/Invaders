#ifndef GAME_H_
#define GAME_H_

#include <SDL.h>

#include "core/coordinator.h"
#include "systems/render_system.h"

namespace invaders {

class Game {
public:
  Game();
  ~Game();

  void init();

  void handle_events(SDL_Event& event);
  void update(float dt);

  bool is_running() const { return is_running_; }

private:
  bool is_running_ = true;
  Coordinator coordinator_;
  // Owned by coordinator_, which outlives every use of this pointer
  RenderSystem* render_system_ = nullptr;
};

} // namespace invaders

#endif // GAME_H_
