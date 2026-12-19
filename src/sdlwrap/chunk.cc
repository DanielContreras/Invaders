#include <sdlwrap/chunk.h>

#include "log.h"
#include "sdlwrap/error.h"

namespace SDLWrap {

Chunk::Chunk(const std::string& path) : chunk_(Mix_LoadWAV(path.c_str())) {
  if (chunk_ == nullptr)
    throw Error("Mix_LoadWAV failed for " + path);
  CORE_DEBUG("Chunk successfully loaded");
}

Mix_Chunk* Chunk::get_chunk() const { return chunk_.get(); }

} // namespace SDLWrap
