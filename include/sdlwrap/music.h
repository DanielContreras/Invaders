#ifndef MUSIC_H_
#define MUSIC_H_

#include <SDL_mixer.h>

#include <string>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

/// A longer piece of music. A Mixer plays only one at a time.
class Music {
public:
  /// Loads a music file. A Mixer has to exist first.
  ///
  /// @param path The file, relative to the folder the game runs from.
  /// @throws Error If the file can't be loaded.
  explicit Music(const std::string& path);

  /// SDL_mixer's own music.
  ///
  /// It's only for passing to SDL functions. This object still owns it, so don't free it.
  Mix_Music* get_music() const;
  /// The format of the file, like `MUS_OGG` or `MUS_MP3`.
  Mix_MusicType get_type() const;

private:
  UniquePtr<Mix_Music, Mix_FreeMusic> music_;
};

} // namespace SDLWrap

#endif // MUSIC_H_
