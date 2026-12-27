#ifndef SDL_H_
#define SDL_H_

#include <stdint.h>

/// C++ classes around SDL and its libraries for images, text and sound.
///
/// Each class frees what it loads or creates when it's destroyed. If SDL can't create or load
/// something, they throw an Error.
namespace SDLWrap {

/// SDL itself. It has to exist before anything else in SDLWrap, and until everything else is gone.
class SDL {
public:
  /// Starts SDL.
  ///
  /// @param flags The parts to start, like `SDL_INIT_VIDEO | SDL_INIT_AUDIO`.
  /// @throws Error If SDL can't start.
  explicit SDL(uint32_t flags);
  /// Shuts down SDL, and SDL_ttf if it was started.
  ~SDL();

  // Initializes and shuts down SDL itself, so there must only ever be one
  SDL(const SDL&) = delete;
  SDL& operator=(const SDL&) = delete;

  /// Starts SDL_ttf, which Font needs.
  ///
  /// @throws Error If SDL_ttf can't start.
  void init_TTF();

  /// Starts more parts of SDL.
  ///
  /// @param flags The parts to start, like `SDL_INIT_AUDIO`.
  /// @throws Error If one of them can't start.
  void init_subsystems(uint32_t flags);
  /// Shuts down parts of SDL.
  ///
  /// @param flags The parts to shut down, like `SDL_INIT_AUDIO`.
  void quit_subsystems(uint32_t flags);
};

} // namespace SDLWrap

#endif // SDL_H_
