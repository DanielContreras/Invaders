#include "game/game.h"

#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

#include "components/animation.h"
#include "components/bonus_ship.h"
#include "components/bounds.h"
#include "components/collider.h"
#include "components/destroy_off_screen.h"
#include "components/frame_timer.h"
#include "components/invader.h"
#include "components/invader_bullet.h"
#include "components/lifetime.h"
#include "components/player.h"
#include "components/player_bullet.h"
#include "components/renderable.h"
#include "components/rigid_body.h"
#include "components/shield.h"
#include "components/transform.h"
#include "core/types.h"
#include "game/bonus.h"
#include "game/formation.h"
#include "game/hud.h"
#include "game/shields.h"
#include "log.h"
#include "sdlwrap/surface.h"
#include "systems/animation_system.h"
#include "systems/bounds_system.h"
#include "systems/collision_system.h"
#include "systems/fleet_system.h"
#include "systems/invader_bullet_system.h"
#include "systems/invader_fire_system.h"
#include "systems/lifetime_system.h"
#include "systems/movement_system.h"
#include "systems/off_screen_system.h"
#include "systems/player_bullet_system.h"
#include "systems/player_system.h"
#include "systems/render_system.h"
#include "utils.h"

namespace invaders {

namespace {

// player.png holds three 11x8 frames: the ship first, then two explosion frames
constexpr SDL_Rect ship_sprite{0, 0, 11, 8};
// The furthest right the ship can be with all of it still on screen
constexpr float ship_max_x = utils::width - static_cast<float>(ship_sprite.w) * utils::pixel_scale;
// Centered, near the bottom of the screen
constexpr Vec2 ship_start{ship_max_x / 2, utils::height - 32.0f * utils::pixel_scale};

} // namespace

Game::Game(SDLWrap::Renderer& renderer, SDLWrap::Mixer& mixer)
    : renderer_(renderer), sounds_(mixer) {
  LOG_DEBUG("Game initialized");
}

Game::~Game() { LOG_DEBUG("Game destroyed"); }

void Game::init() {
  coordinator_.register_component<Animation>();
  coordinator_.register_component<BonusShip>();
  coordinator_.register_component<Bounds>();
  coordinator_.register_component<Collider>();
  coordinator_.register_component<DestroyOffScreen>();
  coordinator_.register_component<FrameTimer>();
  coordinator_.register_component<Invader>();
  coordinator_.register_component<InvaderBullet>();
  coordinator_.register_component<Lifetime>();
  coordinator_.register_component<Player>();
  coordinator_.register_component<PlayerBullet>();
  coordinator_.register_component<RigidBody>();
  coordinator_.register_component<Shield>();
  coordinator_.register_component<Transform>();
  coordinator_.register_component<Renderable>();

  animation_system_ = &coordinator_.register_system<AnimationSystem>(
    coordinator_.make_signature<Animation, FrameTimer, Renderable>());
  bounds_system_ =
    &coordinator_.register_system<BoundsSystem>(coordinator_.make_signature<Transform, Bounds>());
  collision_system_ = &coordinator_.register_system<CollisionSystem>(
    coordinator_.make_signature<Collider, Transform>());
  fleet_system_ = &coordinator_.register_system<FleetSystem>(
    coordinator_.make_signature<Invader, Animation, Transform, Renderable>());
  invader_bullet_system_ = &coordinator_.register_system<InvaderBulletSystem>(
    coordinator_.make_signature<InvaderBullet>());
  invader_fire_system_ = &coordinator_.register_system<InvaderFireSystem>(
    coordinator_.make_signature<Invader, Transform>());
  lifetime_system_ =
    &coordinator_.register_system<LifetimeSystem>(coordinator_.make_signature<Lifetime>());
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
  bonus_explosion_texture_.load_from_file(renderer_, "res/txrs/ufo_explosion.png");
  bonus_ship_texture_.load_from_file(renderer_, "res/txrs/ufo.png");
  explosion_texture_.load_from_file(renderer_, "res/txrs/explosion.png");
  invaders_texture_.load_from_file(renderer_, "res/txrs/invaders.png");
  player_texture_.load_from_file(renderer_, "res/txrs/player.png");
  projectile_texture_.load_from_file(renderer_, "res/txrs/projectile.png");
  // The font is drawn on a grid of 8x8 pixels, so this is the size where it looks sharp
  font_.load_from_file("res/fonts/PressStart2P-Regular.ttf", 8);

  create_player();
  create_invaders();
  create_shields();
  create_hud();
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
  if (is_over_) {
    return;
  }
  // Like in the original game, everything else stops while the ship explodes
  if (ship_explosion_left_ > 0) {
    update_ship_explosion(dt);
    return;
  }

  // The order matters: steering sets the velocity, movement applies it, and then bounds pulls
  // back what has to stay on screen and off-screen destroys what has left it
  player_system_->update(coordinator_, input_);
  movement_system_->update(coordinator_, dt);
  fleet_system_->update(coordinator_, dt);
  bounds_system_->update(coordinator_);
  off_screen_system_->update(coordinator_);
  lifetime_system_->update(coordinator_, dt);
  animation_system_->update(coordinator_, dt);
  update_bonus_ship(dt);
  reload_left_ -= dt;

  // Everything is where it ends up this frame, so this is the time to look for hits
  handle_collisions();

  // The invaders have landed, so it doesn't matter how many lives are left
  if (fleet_system_->reached(coordinator_, ship_start.y)) {
    lives_ = 0;
    explode_ship();
  }

  // Nobody shoots if the ship was just hit
  if (ship_explosion_left_ > 0) {
    return;
  }

  update_wave(dt);
  update_sounds(dt);

  // After the collisions, so an invader that was just destroyed can't shoot
  if (const auto shooter = invader_fire_system_->update(coordinator_, dt)) {
    fire_invader_bullet(*shooter);
  }

  // Last, so the bullet starts from where the ship ends up this frame. Like in the original game,
  // the next shot also waits for the explosion of the last hit to end
  if (input_.fire && !player_bullet_system_->any_on_screen(coordinator_) && reload_left_ <= 0) {
    fire_bullet();
  }
}

void Game::render() { render_system_->render(coordinator_, renderer_); }

void Game::create_player() {
  constexpr float scale = utils::pixel_scale;
  // 60 of the original screen's pixels per second: one per frame at 60 fps
  constexpr float speed = 60 * scale;

  const Entity player = coordinator_.create_entity();
  player_ = player;

  coordinator_.add_component(player, Transform{.position = ship_start, .scale = {scale, scale}});
  coordinator_.add_component(player,
                             Renderable{.texture = &player_texture_, .source = ship_sprite});
  // Starts at rest: PlayerSystem sets the velocity from the keyboard
  coordinator_.add_component(player, RigidBody{});
  coordinator_.add_component(player, Player{.speed = speed});
  coordinator_.add_component(player, Bounds{.min_x = 0, .max_x = ship_max_x});
  coordinator_.add_component(
    player, Collider{{0, 0, static_cast<float>(ship_sprite.w), static_cast<float>(ship_sprite.h)}});
}

void Game::create_invaders() {
  constexpr float scale = utils::pixel_scale;
  const Vec2 drop{0, formation::wave_drop(wave_) * scale};

  for (int row = 0; row < formation::rows; ++row) {
    const InvaderType type = formation::type_in_row(row);

    for (int column = 0; column < formation::columns; ++column) {
      const Entity invader = coordinator_.create_entity();
      coordinator_.add_component(
        invader,
        Transform{.position = formation::position(row, column) + drop, .scale = {scale, scale}});
      coordinator_.add_component(
        invader, Renderable{.texture = &invaders_texture_, .source = formation::sprite(type)});
      coordinator_.add_component(invader, Collider{formation::hitbox(type)});
      coordinator_.add_component(invader, Animation{.frame_count = formation::frame_count});
      coordinator_.add_component(invader, Invader{.type = type, .column = column});
    }
  }
}

void Game::create_shields() {
  constexpr float scale = utils::pixel_scale;

  for (int i = 0; i < shields::count; ++i) {
    const Entity shield = coordinator_.create_entity();
    coordinator_.add_component(
      shield, Transform{.position = shields::position(i), .scale = {scale, scale}});
    coordinator_.add_component(
      shield, Renderable{.texture = &shields_texture_,
                         .source = {i * Shield::width, 0, Shield::width, Shield::height}});
    coordinator_.add_component(shield, Collider{{0, 0, Shield::width, Shield::height}});
    coordinator_.add_component(shield, shields::create());
    shields_.push_back(shield);
  }
  draw_shields();
}

void Game::draw_shields() {
  // The same green as the ship
  constexpr SDL_Color green{0, 255, 0, 255};

  SDLWrap::Surface surface(shields::count * Shield::width, Shield::height);
  for (const Entity entity : shields_) {
    const auto& shield = coordinator_.get_component<Shield>(entity);
    const int left = coordinator_.get_component<Renderable>(entity).source.x;

    for (int y = 0; y < Shield::height; ++y) {
      for (int x = 0; x < Shield::width; ++x) {
        if (shield.pixels[y][x]) {
          surface.fill({left + x, y, 1, 1}, green);
        }
      }
    }
  }
  shields_texture_.create_from_surface(renderer_, surface);
}

void Game::create_hud() {
  // Where the original game shows them, in its own pixels
  create_text(score_label_texture_, "SCORE<1>", {8, 8});
  score_text_ = create_text(score_texture_, format_score(score_), {24, 24});
  create_text(high_score_label_texture_, "HI-SCORE", {80, 8});
  high_score_text_ = create_text(high_score_texture_, format_score(high_score_), {88, 24});
  lives_text_ = create_text(lives_texture_, std::to_string(lives_), {8, 240});

  constexpr float scale = utils::pixel_scale;
  // From one ship's left edge to the next one's
  constexpr float spacing = 16;

  // The ship the player steers is one of the lives, so it isn't a spare
  for (int i = 0; i < lives_ - 1; ++i) {
    const Vec2 position{24 + static_cast<float>(i) * spacing, 240};

    const Entity ship = coordinator_.create_entity();
    coordinator_.add_component(ship,
                               Transform{.position = position * scale, .scale = {scale, scale}});
    coordinator_.add_component(ship,
                               Renderable{.texture = &player_texture_, .source = ship_sprite});
    spare_ships_.push_back(ship);
  }
}

Entity Game::create_text(SDLWrap::Texture& texture, const std::string& text, Vec2 position) {
  constexpr float scale = utils::pixel_scale;

  const Entity entity = coordinator_.create_entity();
  coordinator_.add_component(entity,
                             Transform{.position = position * scale, .scale = {scale, scale}});
  // set_text fills in the source, because the size depends on the text
  coordinator_.add_component(entity, Renderable{.texture = &texture});
  set_text(entity, texture, text);
  return entity;
}

void Game::set_text(Entity entity, SDLWrap::Texture& texture, const std::string& text) {
  constexpr SDL_Color white{255, 255, 255, 255};

  texture.update_text(renderer_, font_, text, white);
  coordinator_.get_component<Renderable>(entity).source = {0, 0, texture.get_width(),
                                                           texture.get_height()};
}

void Game::update_lives() {
  set_text(lives_text_, lives_texture_, std::to_string(lives_));

  while (!spare_ships_.empty() && std::ssize(spare_ships_) >= lives_) {
    coordinator_.destroy_entity(spare_ships_.back());
    spare_ships_.pop_back();
  }
}

void Game::fire_bullet() {
  // The top left of projectile.png
  constexpr SDL_Rect sprite{0, 0, 1, 4};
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
  ++shots_;
  sounds_.shoot();
}

void Game::fire_invader_bullet(Entity invader) {
  // Below the player's bullet, projectile.png has one row per type: squiggly, plunger and rolling.
  // Each one has four 3x7 frames, side by side
  constexpr int type_count = 3;
  constexpr int frame_count = 4;
  const SDL_Rect sprite{0, 8 + next_invader_bullet_ * 8, 3, 7};
  // Take turns, so there's always a mix
  next_invader_bullet_ = (next_invader_bullet_ + 1) % type_count;

  constexpr float scale = utils::pixel_scale;
  // 80 of the original screen's pixels per second: a third of the player's bullet
  constexpr float speed = 80 * scale;
  // How long each picture shows: 3 frames at 60 fps
  constexpr float seconds_per_frame = 3.0f / 60.0f;

  const Vec2 invader_position = coordinator_.get_component<Transform>(invader).position;

  // Centered on the invader, with the bullet's top touching the invader's bottom
  const Vec2 position{invader_position.x + (formation::sprite_width - sprite.w) * scale / 2,
                      invader_position.y + formation::sprite_height * scale};

  const Entity bullet = coordinator_.create_entity();
  coordinator_.add_component(bullet, Transform{.position = position, .scale = {scale, scale}});
  coordinator_.add_component(bullet, Renderable{.texture = &projectile_texture_, .source = sprite});
  coordinator_.add_component(bullet, RigidBody{.velocity = {0, speed}});
  coordinator_.add_component(
    bullet, Collider{{0, 0, static_cast<float>(sprite.w), static_cast<float>(sprite.h)}});
  coordinator_.add_component(bullet, Animation{.frame_count = frame_count});
  coordinator_.add_component(bullet, FrameTimer{.seconds_per_frame = seconds_per_frame});
  coordinator_.add_component(bullet, InvaderBullet{});
  coordinator_.add_component(bullet, DestroyOffScreen{});
}

void Game::handle_collisions() {
  for (const Collision& hit : collision_system_->find_collisions(coordinator_)) {
    // The attacker can be either one, so try both ways around
    handle_hit(hit.first, hit.second);
    handle_hit(hit.second, hit.first);
  }
}

void Game::handle_hit(Entity attacker, Entity target) {
  // An earlier hit this frame may have destroyed one of them. Then it has no components left, so
  // neither of these matches
  if (coordinator_.has_component<PlayerBullet>(attacker) &&
      coordinator_.has_component<Invader>(target)) {
    coordinator_.destroy_entity(attacker);
    destroy_invader(target);
  } else if (coordinator_.has_component<PlayerBullet>(attacker) &&
             coordinator_.has_component<BonusShip>(target)) {
    coordinator_.destroy_entity(attacker);
    destroy_bonus_ship(target);
  } else if (coordinator_.has_component<InvaderBullet>(attacker) &&
             coordinator_.has_component<Player>(target)) {
    lose_life();
  } else if (coordinator_.has_component<Shield>(target)) {
    hit_shield(attacker, target);
  }
}

void Game::hit_shield(Entity attacker, Entity shield) {
  const bool is_player_bullet = coordinator_.has_component<PlayerBullet>(attacker);
  const bool is_bullet = is_player_bullet || coordinator_.has_component<InvaderBullet>(attacker);
  if (!is_bullet && !coordinator_.has_component<Invader>(attacker)) {
    return;
  }

  // Where the attacker is, in the shield's own pixels
  const Vec2 offset = coordinator_.get_component<Transform>(attacker).position -
                      coordinator_.get_component<Transform>(shield).position;
  Rect box = coordinator_.get_component<Collider>(attacker).box;
  box.x += offset.x / utils::pixel_scale;
  box.y += offset.y / utils::pixel_scale;

  auto& pixels = coordinator_.get_component<Shield>(shield);
  if (!is_bullet) {
    if (shields::erase(pixels, box)) {
      draw_shields();
    }
    return;
  }

  const auto direction = is_player_bullet ? shields::Direction::up : shields::Direction::down;
  if (shields::hit(pixels, box, direction)) {
    coordinator_.destroy_entity(attacker);
    draw_shields();
  }
}

void Game::destroy_invader(Entity invader) {
  // All of explosion.png
  constexpr SDL_Rect sprite{0, 0, 13, 7};
  constexpr float scale = utils::pixel_scale;
  // 16 frames at 60 fps, like the original game
  constexpr float seconds = 16.0f / 60.0f;

  score_ += points(coordinator_.get_component<Invader>(invader).type);
  LOG_INFO("Score: {}", score_);
  sounds_.hit_invader();
  set_text(score_text_, score_texture_, format_score(score_));

  // Read the position before destroying the invader, because its components go with it
  const Vec2 invader_position = coordinator_.get_component<Transform>(invader).position;
  coordinator_.destroy_entity(invader);

  // Centered on where the invader was
  const Vec2 position{invader_position.x + (formation::sprite_width - sprite.w) * scale / 2,
                      invader_position.y + (formation::sprite_height - sprite.h) * scale / 2};

  const Entity explosion = coordinator_.create_entity();
  coordinator_.add_component(explosion, Transform{.position = position, .scale = {scale, scale}});
  coordinator_.add_component(explosion,
                             Renderable{.texture = &explosion_texture_, .source = sprite});
  coordinator_.add_component(explosion, Lifetime{seconds});
  reload_left_ = seconds;
}

void Game::update_bonus_ship(float dt) {
  next_bonus_ship_ -= dt;
  if (next_bonus_ship_ <= 0 && std::ssize(fleet_system_->entities_) >= bonus::min_invaders) {
    next_bonus_ship_ = bonus::interval;
    create_bonus_ship();
  }

  if (bonus_explosion_left_ > 0) {
    bonus_explosion_left_ -= dt;
    if (bonus_explosion_left_ <= 0) {
      show_bonus_points();
    }
  }
}

void Game::create_bonus_ship() {
  constexpr float scale = utils::pixel_scale;
  // How long each picture of the lights shows: 6 frames at 60 fps
  constexpr float seconds_per_frame = 6.0f / 60.0f;
  constexpr float width = bonus::sprite_width;
  constexpr float height = bonus::sprite_height;

  // It starts with one column of pixels on screen, or it would count as having left already
  const bool from_left = bonus::from_left(shots_);
  const float left = from_left ? (1 - width) * scale : utils::width - scale;
  const float speed = (from_left ? bonus::speed : -bonus::speed) * scale;

  const Entity ship = coordinator_.create_entity();
  bonus_ship_ = ship;
  coordinator_.add_component(
    ship, Transform{.position = {left, bonus::top * scale}, .scale = {scale, scale}});
  coordinator_.add_component(
    ship, Renderable{.texture = &bonus_ship_texture_,
                     .source = {0, 0, bonus::sprite_width, bonus::sprite_height}});
  coordinator_.add_component(ship, RigidBody{.velocity = {speed, 0}});
  coordinator_.add_component(ship, Collider{{0, 0, width, height}});
  coordinator_.add_component(ship, Animation{.frame_count = bonus::frame_count});
  coordinator_.add_component(ship, FrameTimer{.seconds_per_frame = seconds_per_frame});
  coordinator_.add_component(ship, BonusShip{});
  coordinator_.add_component(ship, DestroyOffScreen{});
}

void Game::destroy_bonus_ship(Entity ship) {
  // All of ufo_explosion.png
  constexpr SDL_Rect sprite{0, 0, 20, 7};
  constexpr float scale = utils::pixel_scale;
  // 21 frames at 60 fps, like the original game
  constexpr float seconds = 21.0f / 60.0f;

  // There's only ever one bullet, so the last shot is the one that hit
  bonus_points_ = bonus::points(shots_);
  score_ += bonus_points_;
  LOG_INFO("Bonus ship: {} points. Score: {}", bonus_points_, score_);
  sounds_.hit_bonus_ship();
  set_text(score_text_, score_texture_, format_score(score_));

  // Read the position before destroying the ship, because its components go with it
  const Vec2 ship_position = coordinator_.get_component<Transform>(ship).position;
  coordinator_.destroy_entity(ship);

  bonus_center_x_ = ship_position.x / scale + bonus::sprite_width / 2.0f;
  bonus_explosion_left_ = seconds;

  const Vec2 position{(bonus_center_x_ - sprite.w / 2.0f) * scale, ship_position.y};

  const Entity explosion = coordinator_.create_entity();
  coordinator_.add_component(explosion, Transform{.position = position, .scale = {scale, scale}});
  coordinator_.add_component(explosion,
                             Renderable{.texture = &bonus_explosion_texture_, .source = sprite});
  coordinator_.add_component(explosion, Lifetime{seconds});
}

void Game::show_bonus_points() {
  // 72 frames at 60 fps, like the original game
  constexpr float seconds = 72.0f / 60.0f;
  // Every character of the font is 8 pixels wide
  constexpr float character_width = 8;
  constexpr float screen_width = static_cast<float>(utils::width) / utils::pixel_scale;

  const std::string text = std::to_string(bonus_points_);
  const float width = static_cast<float>(text.size()) * character_width;
  // Centered on where the ship was, but never partly off the screen
  const float left = std::clamp(bonus_center_x_ - width / 2, 0.0f, screen_width - width);

  const Entity points = create_text(bonus_points_texture_, text, {left, bonus::top});
  coordinator_.add_component(points, Lifetime{seconds});
}

void Game::update_wave(float dt) {
  // 48 frames at 60 fps, like the original game
  constexpr float pause = 48.0f / 60.0f;

  if (!fleet_system_->entities_.empty()) {
    return;
  }
  wave_over_for_ += dt;
  if (wave_over_for_ >= pause) {
    start_next_wave();
  }
}

void Game::start_next_wave() {
  ++wave_;
  wave_over_for_ = 0.0f;
  LOG_INFO("Wave {}", wave_ + 1);

  // Bullets and the bonus ship are what can fly off the screen, and explosions and points are what
  // has a lifetime. Copied first, because destroying an entity changes the systems' lists
  std::vector<Entity> leftovers(off_screen_system_->entities_.begin(),
                                off_screen_system_->entities_.end());
  leftovers.insert(leftovers.end(), lifetime_system_->entities_.begin(),
                   lifetime_system_->entities_.end());
  for (const Entity entity : leftovers) {
    coordinator_.destroy_entity(entity);
  }

  // Like in the original game, the bonus ship's timer and points also start over
  shots_ = 0;
  next_bonus_ship_ = bonus::interval;
  bonus_explosion_left_ = 0.0f;

  coordinator_.get_component<Transform>(player_).position = ship_start;
  for (const Entity shield : shields_) {
    coordinator_.get_component<Shield>(shield) = shields::create();
  }
  draw_shields();

  fleet_system_->reset();
  invader_fire_system_->reset();
  march_ = {};
  create_invaders();
}

void Game::update_sounds(float dt) {
  if (const auto note = march_.update(static_cast<int>(fleet_system_->entities_.size()), dt)) {
    sounds_.march(*note);
  }
  sounds_.hum(coordinator_.has_component<BonusShip>(bonus_ship_));
}

void Game::lose_life() {
  --lives_;
  LOG_INFO("Lives: {}", lives_);
  explode_ship();
}

void Game::explode_ship() {
  ship_explosion_left_ = 1.0f;
  sounds_.explode_ship();
  // Everything stands still now. update_sounds starts it again if the bonus ship is still there
  sounds_.hum(false);
  update_lives();
  // Also the one that hit, so it can't hit twice, and the ship doesn't come back under another
  invader_bullet_system_->destroy_all(coordinator_);
}

void Game::update_ship_explosion(float dt) {
  // How long each explosion frame shows: 5 frames at 60 fps
  constexpr float frame_seconds = 5.0f / 60.0f;

  SDL_Rect& source = coordinator_.get_component<Renderable>(player_).source;
  ship_explosion_left_ -= dt;

  if (ship_explosion_left_ > 0) {
    // Goes back and forth between 0 and 1. The explosion frames come after the ship
    const int frame = static_cast<int>(ship_explosion_left_ / frame_seconds) % 2;
    source.x = (1 + frame) * source.w;
    return;
  }

  if (lives_ == 0) {
    is_over_ = true;
    LOG_INFO("Game over. Score: {}", score_);
    // Like in the original game, the high score only changes once the game is over
    high_score_ = std::max(high_score_, score_);
    set_text(high_score_text_, high_score_texture_, format_score(high_score_));
    return;
  }

  source = ship_sprite;
  coordinator_.get_component<Transform>(player_).position = ship_start;
}

} // namespace invaders
