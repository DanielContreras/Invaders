#ifndef CHUNK_H_
#define CHUNK_H_

#include <SDL_mixer.h>

#include <string>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

/// A short sound, like an explosion. A Mixer can play several at the same time.
class Chunk {
public:
  /// Loads a sound file. A Mixer has to exist first.
  ///
  /// @param path The file, relative to the folder the game runs from.
  /// @throws Error If the file can't be loaded.
  explicit Chunk(const std::string& path);

  /// SDL_mixer's own sound.
  ///
  /// It's only for passing to SDL functions. This object still owns it, so don't free it.
  Mix_Chunk* get_chunk() const;

private:
  UniquePtr<Mix_Chunk, Mix_FreeChunk> chunk_;
};

} // namespace SDLWrap

#endif // CHUNK_H_
