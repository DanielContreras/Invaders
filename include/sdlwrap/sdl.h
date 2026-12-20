#ifndef SDL_H_
#define SDL_H_

#include <stdint.h>

namespace SDLWrap {

class SDL {
public:
  explicit SDL(uint32_t flags);
  ~SDL();

  // Initializes and shuts down SDL itself, so there must only ever be one
  SDL(const SDL&) = delete;
  SDL& operator=(const SDL&) = delete;

  void init_TTF();

  void init_subsystems(uint32_t flags);
  void quit_subsystems(uint32_t flags);
};

} // namespace SDLWrap

#endif // SDL_H_
