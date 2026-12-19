#ifndef SDLWRAP_ERROR_H_
#define SDLWRAP_ERROR_H_

#include <SDL.h>

#include <stdexcept>
#include <string>

namespace SDLWrap {

// Thrown when an SDL call fails. The message ends with SDL's own error text.
// SDL_image, SDL_ttf and SDL_mixer report errors through SDL_GetError() too.
class Error : public std::runtime_error {
public:
  explicit Error(const std::string& what) : std::runtime_error(what + ": " + SDL_GetError()) {}
};

} // namespace SDLWrap

#endif // SDLWRAP_ERROR_H_
