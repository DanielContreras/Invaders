#ifndef CHUNK_H_
#define CHUNK_H_

#include <SDL_mixer.h>

#include <string>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

class Chunk {
public:
  explicit Chunk(const std::string& path);

  Mix_Chunk* get_chunk() const;

private:
  UniquePtr<Mix_Chunk, Mix_FreeChunk> chunk_;
};

} // namespace SDLWrap

#endif // CHUNK_H_
