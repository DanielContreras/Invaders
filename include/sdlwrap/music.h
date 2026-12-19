#ifndef MUSIC_H_
#define MUSIC_H_

#include <SDL_mixer.h>

#include <string>

namespace SDLWrap {

class Music {
public:
  Music(const std::string& path);
  ~Music();

  Mix_Music* get_music() const;
  Mix_MusicType get_type() const;

private:
  Mix_Music* music_ = nullptr;
};

} // namespace SDLWrap

#endif // MUSIC_H_
