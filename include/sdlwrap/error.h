#ifndef SDLWRAP_ERROR_H_
#define SDLWRAP_ERROR_H_

#include <SDL.h>

#include <stdexcept>
#include <string>

namespace SDLWrap {

/// Thrown when an SDL call fails. The message ends with SDL's own error text.
///
/// It works for SDL_image, SDL_ttf and SDL_mixer too, because they all report errors the same way.
class Error : public std::runtime_error {
public:
  /// Creates the error right after the call that failed, before SDL's error text can change.
  ///
  /// @param what What failed, like "SDL_Init failed".
  explicit Error(const std::string& what) : std::runtime_error(what + ": " + SDL_GetError()) {}
};

} // namespace SDLWrap

#endif // SDLWRAP_ERROR_H_
