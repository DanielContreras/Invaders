#include "game/sounds.h"

#include <cstddef>

#include "sdlwrap/mixer.h"

namespace invaders {

namespace {

// Every kind of sound has its own channel, so it can only cut off itself. SDL_mixer has 8
constexpr int shoot_channel = 0;
constexpr int hit_channel = 1;
constexpr int explosion_channel = 2;
constexpr int march_channel = 3;
constexpr int hum_channel = 4;

// How loud the game is, from 0 to 1
constexpr float volume = 0.6f;

} // namespace

// Paths are relative to the repo root, where `--target run` starts the game
Sounds::Sounds(SDLWrap::Mixer& mixer)
    : mixer_(mixer), shoot_("res/sfx/shoot.wav"), invader_hit_("res/sfx/invader_hit.wav"),
      bonus_ship_hit_("res/sfx/bonus_ship_hit.wav"), ship_explosion_("res/sfx/ship_explosion.wav"),
      march_{SDLWrap::Chunk("res/sfx/march1.wav"), SDLWrap::Chunk("res/sfx/march2.wav"),
             SDLWrap::Chunk("res/sfx/march3.wav"), SDLWrap::Chunk("res/sfx/march4.wav")},
      hum_("res/sfx/bonus_ship.wav") {
  mixer_.set_volume(volume);
}

void Sounds::shoot() { mixer_.play_channel(shoot_channel, shoot_); }

void Sounds::hit_invader() { mixer_.play_channel(hit_channel, invader_hit_); }

void Sounds::hit_bonus_ship() { mixer_.play_channel(hit_channel, bonus_ship_hit_); }

void Sounds::explode_ship() { mixer_.play_channel(explosion_channel, ship_explosion_); }

void Sounds::march(int note) {
  mixer_.play_channel(march_channel, march_[static_cast<std::size_t>(note)]);
}

void Sounds::hum(bool on) {
  if (on == is_humming_) {
    return;
  }
  is_humming_ = on;

  if (on) {
    // -1 repeats it until it's stopped
    mixer_.play_channel(hum_channel, hum_, -1);
  } else {
    mixer_.halt_channel(hum_channel);
  }
}

} // namespace invaders
