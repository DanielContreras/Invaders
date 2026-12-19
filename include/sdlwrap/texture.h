#ifndef TEXTURE_H_
#define TEXTURE_H_

#include <SDL.h>

#include <string>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

class Renderer;
class Surface;
class Font;

class Texture {
public:
  Texture() = default;
  Texture(Renderer& renderer, const std::string& path);
  Texture(Renderer& renderer, const Surface& surface);

  Texture& load_from_file(Renderer& renderer, const std::string& path);
  Texture& create_from_surface(Renderer& renderer, const Surface& surface);
  Texture& update_text(Renderer& renderer, Font& font, const std::string& text, SDL_Color color);
  void destroy();
  SDL_Texture* get_texture() const;
  int get_width() const;
  int get_height() const;

private:
  UniquePtr<SDL_Texture, SDL_DestroyTexture> texture_;
};

} // namespace SDLWrap

#endif // TEXTURE_H_
