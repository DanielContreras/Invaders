#ifndef MUSIC_H_
#define MUSIC_H_

#include <SDL_mixer.h>

#include <string>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

class Music {
public:
  explicit Music(const std::string& path);

  Mix_Music* get_music() const;
  Mix_MusicType get_type() const;

private:
  UniquePtr<Mix_Music, Mix_FreeMusic> music_;
};

} // namespace SDLWrap

#endif // MUSIC_H_
