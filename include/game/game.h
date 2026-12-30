#ifndef GAME_H_
#define GAME_H_

#include <SDL.h>

#include <string>
#include <vector>

#include "core/coordinator.h"
#include "game/bonus.h"
#include "game/input.h"
#include "game/march.h"
#include "game/sounds.h"
#include "math/vec2.h"
#include "sdlwrap/font.h"
#include "sdlwrap/texture.h"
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

namespace SDLWrap {
class Mixer;
class Renderer;
} // namespace SDLWrap

namespace invaders {

/// The whole game: its entities, its systems and its rules.
///
/// Call init() once. Then, for every frame, call handle_events(), update() at least once, and
/// render(), until is_running() is false.
class Game {
public:
  /// Prepares an empty game, and loads its sounds.
  ///
  /// @param renderer Draws the game. It isn't owned, so it must outlive the game.
  /// @param mixer Plays the sounds. It isn't owned either.
  /// @throws SDLWrap::Error If a sound can't be loaded.
  Game(SDLWrap::Renderer& renderer, SDLWrap::Mixer& mixer);
  ~Game();

  /// Loads the textures and the font, and creates the starting entities.
  ///
  /// @throws SDLWrap::Error If a texture or the font can't be loaded.
  void init();
  /// Handles everything SDL reports since the last frame, and reads the keyboard.
  ///
  /// @param event Where SDL puts each event. What it holds before and after doesn't matter.
  void handle_events(SDL_Event& event);
  /// Moves the game forward. After game over, it does nothing.
  ///
  /// Hits are only noticed where things end up, so dt shouldn't be longer than utils::max_step.
  ///
  /// @param dt The time since the last update, in seconds.
  void update(float dt);
  /// Draws the current frame.
  void render();

  /// Whether to keep going. It's false once the player closes the window.
  bool is_running() const { return is_running_; }

private:
  void create_player();
  // Creates the whole formation, as low as the current wave starts
  void create_invaders();
  void create_shields();
  // Draws all shields into their texture. Call it when one of them changes
  void draw_shields();
  // Creates the scores at the top of the screen, and the lives at the bottom
  void create_hud();
  // Creates an entity that shows a text. The position is in the original screen's pixels
  Entity create_text(SDLWrap::Texture& texture, const std::string& text, Vec2 position);
  // Changes the text that an entity from create_text shows
  void set_text(Entity entity, SDLWrap::Texture& texture, const std::string& text);
  // Shows how many lives are left, and takes away the spare ships that were used
  void update_lives();
  // Creates a bullet just above the player
  void fire_bullet();
  // Creates a bullet just below the invader
  void fire_invader_bullet(Entity invader);
  // Decides what happens to the entities that touch each other
  void handle_collisions();
  // Does nothing unless the first one is something that can damage the second one
  void handle_hit(Entity attacker, Entity target);
  // Damages the shield if a bullet or an invader touches what's left of it
  void hit_shield(Entity attacker, Entity shield);
  // Adds the invader's points to the score, and leaves an explosion in its place
  void destroy_invader(Entity invader);
  // Sends a bonus ship when it's time for one, and shows the points once a hit one has exploded
  void update_bonus_ship(float dt);
  // Creates a bonus ship at the edge of the screen
  void create_bonus_ship();
  // Adds the bonus ship's points to the score, and leaves an explosion in its place
  void destroy_bonus_ship(Entity ship);
  // Shows for a moment what the last bonus ship was worth, where it was hit
  void show_bonus_points();
  // Once all invaders are gone, waits for a moment and then starts the next wave
  void update_wave(float dt);
  // Clears the screen, repairs the shields, and sends the next, lower formation
  void start_next_wave();
  // Plays the march, and the bonus ship's hum while there is one
  void update_sounds(float dt);
  // Takes a life and blows up the ship
  void lose_life();
  // Starts the ship's explosion. Everything else stops until it ends
  void explode_ship();
  // Animates the explosion. When it ends, the ship comes back, or the game is over
  void update_ship_explosion(float dt);

  bool is_running_ = true;
  // What the player is holding down, read once per frame in handle_events
  InputState input_;
  // Not owned: main() creates the renderer before the game and destroys it after
  SDLWrap::Renderer& renderer_;
  Sounds sounds_;
  March march_;
  Coordinator coordinator_;
  // Owned by coordinator_, which outlives every use of these pointers
  AnimationSystem* animation_system_ = nullptr;
  BoundsSystem* bounds_system_ = nullptr;
  CollisionSystem* collision_system_ = nullptr;
  FleetSystem* fleet_system_ = nullptr;
  InvaderBulletSystem* invader_bullet_system_ = nullptr;
  InvaderFireSystem* invader_fire_system_ = nullptr;
  LifetimeSystem* lifetime_system_ = nullptr;
  MovementSystem* movement_system_ = nullptr;
  OffScreenSystem* off_screen_system_ = nullptr;
  PlayerBulletSystem* player_bullet_system_ = nullptr;
  PlayerSystem* player_system_ = nullptr;
  RenderSystem* render_system_ = nullptr;
  // Declared after coordinator_, so it's destroyed before the entities that point to it
  SDLWrap::Texture bonus_explosion_texture_;
  SDLWrap::Texture bonus_ship_texture_;
  SDLWrap::Texture explosion_texture_;
  SDLWrap::Texture invaders_texture_;
  SDLWrap::Texture player_texture_;
  SDLWrap::Texture projectile_texture_;
  // All shields side by side. Unlike the others, it changes while playing
  SDLWrap::Texture shields_texture_;
  // Each text on screen has its own texture
  SDLWrap::Texture score_label_texture_;
  SDLWrap::Texture score_texture_;
  SDLWrap::Texture high_score_label_texture_;
  SDLWrap::Texture high_score_texture_;
  SDLWrap::Texture lives_texture_;
  SDLWrap::Texture bonus_points_texture_;
  SDLWrap::Font font_;
  // Set by create_player
  Entity player_ = 0;
  // Set by create_shields
  std::vector<Entity> shields_;
  // Set by create_hud
  Entity score_text_ = 0;
  Entity high_score_text_ = 0;
  Entity lives_text_ = 0;
  // The ships at the bottom of the screen: one for each life after the current one
  std::vector<Entity> spare_ships_;
  int score_ = 0;
  // The best score since the game was started
  int high_score_ = 0;
  int lives_ = 3;
  // Which of the three invader bullets comes next, counting from 0
  int next_invader_bullet_ = 0;
  // Which wave this is, counting from 0
  int wave_ = 0;
  // Seconds since the last invader of this wave was hit
  float wave_over_for_ = 0.0f;
  // How many shots the player has fired in this wave. They decide the bonus ship's points and its
  // direction
  int shots_ = 0;
  // Seconds until the player can fire again after hitting an invader
  float reload_left_ = 0.0f;
  // The last bonus ship. Once it's gone, this entity has no BonusShip anymore
  Entity bonus_ship_ = 0;
  // Seconds until the next bonus ship
  float next_bonus_ship_ = bonus::interval;
  // Seconds until the bonus ship's explosion ends, or 0 when it isn't exploding
  float bonus_explosion_left_ = 0.0f;
  // Where the last bonus ship was hit, in the original screen's pixels, and what it was worth
  float bonus_center_x_ = 0.0f;
  int bonus_points_ = 0;
  // Seconds until the ship's explosion ends, or 0 when it isn't exploding
  float ship_explosion_left_ = 0.0f;
  bool is_over_ = false;
};

} // namespace invaders

#endif // GAME_H_
