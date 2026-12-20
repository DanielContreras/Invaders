#ifndef GAME_H_
#define GAME_H_

#include "core/coordinator.h"
#include "sdlwrap/renderer.h"
#include "systems/render_system.h"

using namespace SDLWrap;

class Game {
public:
  Game();
  ~Game();

  void init();

  void handle_events(SDL_Event& event);
  void update(float dt);

  inline bool is_running() { return is_running_; }

private:
  bool is_running_ = true;
  Coordinator coordinator_;
  // Owned by coordinator_, which outlives every use of this pointer
  RenderSystem* render_system_ = nullptr;
};

#endif // GAME_H_
