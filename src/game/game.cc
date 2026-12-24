#include "game/game.h"

#include "components/gravity.h"
#include "components/renderable.h"
#include "components/rigid_body.h"
#include "components/transform.h"
#include "core/types.h"
#include "log.h"
#include "systems/movement_system.h"
#include "systems/render_system.h"
#include "utils.h"

namespace invaders {

Game::Game(SDLWrap::Renderer& renderer) : renderer_(renderer) { LOG_DEBUG("Game initialized"); }

Game::~Game() { LOG_DEBUG("Game destroyed"); }

void Game::init() {
  coordinator_.register_component<Gravity>();
  coordinator_.register_component<RigidBody>();
  coordinator_.register_component<Transform>();
  coordinator_.register_component<Renderable>();

  movement_system_ = &coordinator_.register_system<MovementSystem>(
    coordinator_.make_signature<Transform, RigidBody>());
  render_system_ = &coordinator_.register_system<RenderSystem>(
    coordinator_.make_signature<Transform, Renderable>());

  // Paths are relative to the repo root, where `--target run` starts the game
  player_texture_.load_from_file(renderer_, "res/txrs/si/player.png");

  create_player();
}

void Game::handle_events(SDL_Event& event) {
  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_QUIT) {
      is_running_ = false;
    }
  }
  // SDL_PollEvent keeps SDL's keyboard state up to date, so read it once all events are handled
  const InputState input = read_input(SDL_GetKeyboardState(nullptr));
  if (input != input_) {
    LOG_DEBUG("Input: left {}, right {}, fire {}", input.left, input.right, input.fire);
  }
  input_ = input;
}

void Game::update(float dt) { movement_system_->update(coordinator_, dt); }

void Game::render() { render_system_->render(coordinator_, renderer_); }

void Game::create_player() {
  // player.png holds three 11x8 frames: the ship first, then two explosion frames
  constexpr SDL_Rect ship{0, 0, 11, 8};
  constexpr float scale = utils::pixel_scale;

  const Entity player = coordinator_.create_entity();
  // Centered, near the bottom of the screen
  coordinator_.add_component(
    player, Transform{.position = {(utils::width - ship.w * scale) / 2, utils::height - 32 * scale},
                      .scale = {scale, scale}});
  coordinator_.add_component(player, Renderable{.texture = &player_texture_, .source = ship});
  // Standing still for now: steering (#60) sets its velocity from the keyboard
  coordinator_.add_component(player, RigidBody{});
}

} // namespace invaders
