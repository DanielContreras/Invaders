#include "sdlwrap/music.h"

#include "log.h"
#include "sdlwrap/error.h"

namespace SDLWrap {

Music::Music(const std::string& path) : music_(Mix_LoadMUS(path.c_str())) {
  if (music_ == nullptr)
    throw Error("Mix_LoadMUS failed for " + path);
  CORE_DEBUG("Music successfully loaded");
}

Mix_Music* Music::get_music() const { return music_.get(); }

Mix_MusicType Music::get_type() const { return Mix_GetMusicType(music_.get()); }

} // namespace SDLWrap
