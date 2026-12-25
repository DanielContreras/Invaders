#include "game/game.h"

#include "components/animation.h"
#include "components/bounds.h"
#include "components/collider.h"
#include "components/destroy_off_screen.h"
#include "components/gravity.h"
#include "components/invader.h"
#include "components/player.h"
#include "components/player_bullet.h"
#include "components/renderable.h"
#include "components/rigid_body.h"
#include "components/transform.h"
#include "core/types.h"
#include "game/formation.h"
#include "log.h"
#include "systems/bounds_system.h"
#include "systems/collision_system.h"
#include "systems/fleet_system.h"
#include "systems/movement_system.h"
#include "systems/off_screen_system.h"
#include "systems/player_bullet_system.h"
#include "systems/player_system.h"
#include "systems/render_system.h"
#include "utils.h"

namespace invaders {

Game::Game(SDLWrap::Renderer& renderer) : renderer_(renderer) { LOG_DEBUG("Game initialized"); }

Game::~Game() { LOG_DEBUG("Game destroyed"); }

void Game::init() {
  coordinator_.register_component<Animation>();
  coordinator_.register_component<Bounds>();
  coordinator_.register_component<Collider>();
  coordinator_.register_component<DestroyOffScreen>();
  coordinator_.register_component<Gravity>();
  coordinator_.register_component<Invader>();
  coordinator_.register_component<Player>();
  coordinator_.register_component<PlayerBullet>();
  coordinator_.register_component<RigidBody>();
  coordinator_.register_component<Transform>();
  coordinator_.register_component<Renderable>();

  bounds_system_ =
    &coordinator_.register_system<BoundsSystem>(coordinator_.make_signature<Transform, Bounds>());
  collision_system_ = &coordinator_.register_system<CollisionSystem>(
    coordinator_.make_signature<Collider, Transform>());
  fleet_system_ = &coordinator_.register_system<FleetSystem>(
    coordinator_.make_signature<Invader, Animation, Transform, Renderable>());
  movement_system_ = &coordinator_.register_system<MovementSystem>(
    coordinator_.make_signature<Transform, RigidBody>());
  off_screen_system_ = &coordinator_.register_system<OffScreenSystem>(
    coordinator_.make_signature<DestroyOffScreen, Transform, Renderable>());
  player_bullet_system_ = &coordinator_.register_system<PlayerBulletSystem>(
    coordinator_.make_signature<PlayerBullet, Transform, Renderable>());
  player_system_ =
    &coordinator_.register_system<PlayerSystem>(coordinator_.make_signature<Player, RigidBody>());
  render_system_ = &coordinator_.register_system<RenderSystem>(
    coordinator_.make_signature<Transform, Renderable>());

  // Paths are relative to the repo root, where `--target run` starts the game
  invaders_texture_.load_from_file(renderer_, "res/txrs/si/invaders.png");
  player_texture_.load_from_file(renderer_, "res/txrs/si/player.png");
  projectile_texture_.load_from_file(renderer_, "res/txrs/si/projectile.png");

  create_player();
  create_invaders();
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

void Game::update(float dt) {
  // The order matters: steering sets the velocity, movement applies it, and then bounds pulls
  // back what has to stay on screen and off-screen destroys what has left it
  player_system_->update(coordinator_, input_);
  movement_system_->update(coordinator_, dt);
  fleet_system_->update(coordinator_, dt);
  bounds_system_->update(coordinator_);
  off_screen_system_->update(coordinator_);

  // Everything is where it ends up this frame, so this is the time to look for hits. They're only
  // logged for now. LOG_DEBUG is empty in a Release build, which leaves the variable unused
  for ([[maybe_unused]] const Collision& hit : collision_system_->find_collisions(coordinator_)) {
    LOG_DEBUG("Entities {} and {} collide", hit.first, hit.second);
  }

  // Last, so the bullet starts from where the ship ends up this frame
  if (input_.fire && !player_bullet_system_->any_on_screen(coordinator_)) {
    fire_bullet();
  }
}

void Game::render() { render_system_->render(coordinator_, renderer_); }

void Game::create_player() {
  // player.png holds three 11x8 frames: the ship first, then two explosion frames
  constexpr SDL_Rect ship{0, 0, 11, 8};
  constexpr float scale = utils::pixel_scale;
  // 60 of the original screen's pixels per second: one per frame at 60 fps
  constexpr float speed = 60 * scale;
  // The furthest right the ship can be with all of it still on screen
  constexpr float max_x = utils::width - ship.w * scale;

  const Entity player = coordinator_.create_entity();
  player_ = player;

  // Centered, near the bottom of the screen
  coordinator_.add_component(player, Transform{.position = {max_x / 2, utils::height - 32 * scale},
                                               .scale = {scale, scale}});
  coordinator_.add_component(player, Renderable{.texture = &player_texture_, .source = ship});
  // Starts at rest: PlayerSystem sets the velocity from the keyboard
  coordinator_.add_component(player, RigidBody{});
  coordinator_.add_component(player, Player{.speed = speed});
  coordinator_.add_component(player, Bounds{.min_x = 0, .max_x = max_x});
  coordinator_.add_component(
    player, Collider{{0, 0, static_cast<float>(ship.w), static_cast<float>(ship.h)}});
}

void Game::create_invaders() {
  constexpr float scale = utils::pixel_scale;

  for (int row = 0; row < formation::rows; ++row) {
    const InvaderType type = formation::type_in_row(row);

    for (int column = 0; column < formation::columns; ++column) {
      const Entity invader = coordinator_.create_entity();
      coordinator_.add_component(
        invader, Transform{.position = formation::position(row, column), .scale = {scale, scale}});
      coordinator_.add_component(
        invader, Renderable{.texture = &invaders_texture_, .source = formation::sprite(type)});
      coordinator_.add_component(invader, Collider{formation::hitbox(type)});
      coordinator_.add_component(invader, Animation{.frame_count = formation::frame_count});
      coordinator_.add_component(invader, Invader{.type = type});
    }
  }
}

void Game::fire_bullet() {
  // A 1x4 slice of the solid block at the top left of projectile.png
  constexpr SDL_Rect sprite{1, 0, 1, 4};
  constexpr float scale = utils::pixel_scale;
  // 240 of the original screen's pixels per second: four times as fast as the ship
  constexpr float speed = 240 * scale;

  const Vec2 ship_position = coordinator_.get_component<Transform>(player_).position;
  const SDL_Rect ship = coordinator_.get_component<Renderable>(player_).source;

  // Centered on the ship, with the bullet's bottom touching the ship's top
  const Vec2 position{ship_position.x + (ship.w - sprite.w) * scale / 2,
                      ship_position.y - sprite.h * scale};

  const Entity bullet = coordinator_.create_entity();
  coordinator_.add_component(bullet, Transform{.position = position, .scale = {scale, scale}});
  coordinator_.add_component(bullet, Renderable{.texture = &projectile_texture_, .source = sprite});
  // y grows downwards, so up is negative
  coordinator_.add_component(bullet, RigidBody{.velocity = {0, -speed}});
  coordinator_.add_component(
    bullet, Collider{{0, 0, static_cast<float>(sprite.w), static_cast<float>(sprite.h)}});
  coordinator_.add_component(bullet, PlayerBullet{});
  coordinator_.add_component(bullet, DestroyOffScreen{});
}

} // namespace invaders
