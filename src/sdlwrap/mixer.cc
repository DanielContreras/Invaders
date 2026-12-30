#include "sdlwrap/mixer.h"

#include <SDL_mixer.h>

#include "log.h"
#include "sdlwrap/chunk.h"
#include "sdlwrap/error.h"
#include "sdlwrap/music.h"

namespace SDLWrap {

Mixer::Mixer(int frequency, uint16_t format, int channels, int chunksize) {
  if (Mix_OpenAudio(frequency, format, channels, chunksize) < 0)
    throw Error("Mix_OpenAudio failed");
  LOG_DEBUG("SDL_mixer successfully opened");
}

// Only runs if the constructor finished, so the audio device is always open here
Mixer::~Mixer() {
  Mix_CloseAudio();
  LOG_DEBUG("SDL_Mixer successfully closed");
}

void Mixer::set_volume(float volume) {
  // -1 means every channel
  Mix_Volume(-1, static_cast<int>(volume * MIX_MAX_VOLUME));
}

int Mixer::play_channel(int channel, const Chunk& chunk, int loops) {
  int chan = Mix_PlayChannel(channel, chunk.get_chunk(), loops);
  if (chan == -1) {
    LOG_ERROR("Failed to play chunk. Error: {}", Mix_GetError());
    // TODO: Throw exception?
  }
  return chan;
}

void Mixer::pause_channel(int channel) { Mix_Pause(channel); }

void Mixer::resume_channel(int channel) { Mix_Resume(channel); }

void Mixer::halt_channel(int channel) { Mix_HaltChannel(channel); }

int Mixer::channel_paused(int channel) const { return Mix_Paused(channel); }

int Mixer::channel_playing(int channel) const { return Mix_Playing(channel); }

void Mixer::play_music(const Music& music, int loops) {
  if (Mix_PlayMusic(music.get_music(), loops) == -1) {
    LOG_ERROR("Failed to play music. Error: {}", Mix_GetError());
    // TODO: Throw exception?
  }
}

bool Mixer::playing_music() const { return Mix_PlayingMusic() > 0; }

bool Mixer::is_music_paused() const { return Mix_PausedMusic() > 0; }

void Mixer::pause_music() { Mix_PauseMusic(); }

void Mixer::resume_music() { Mix_ResumeMusic(); }

void Mixer::rewind_music() { Mix_RewindMusic(); }

void Mixer::halt_music() { Mix_HaltMusic(); }

} // namespace SDLWrap
