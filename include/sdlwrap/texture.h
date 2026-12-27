#ifndef TEXTURE_H_
#define TEXTURE_H_

#include <SDL.h>

#include <string>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

class Renderer;
class Surface;
class Font;

/// An image in the graphics card's memory, ready to draw with a Renderer.
///
/// It must be destroyed before the renderer it was created with.
class Texture {
public:
  /// Creates an empty texture. Load something into it before drawing it.
  Texture() = default;
  /// Creates a texture from an image file, like load_from_file().
  Texture(Renderer& renderer, const std::string& path);
  /// Creates a texture from a surface, like create_from_surface().
  Texture(Renderer& renderer, const Surface& surface);

  /// Loads an image file. It replaces what the texture had before.
  ///
  /// @param renderer The renderer that will draw it.
  /// @param path The file, relative to the folder the game runs from.
  /// @return This texture.
  /// @throws Error If the file can't be loaded.
  Texture& load_from_file(Renderer& renderer, const std::string& path);
  /// Copies a surface. It replaces what the texture had before.
  ///
  /// @param renderer The renderer that will draw it.
  /// @param surface The image to copy. The texture doesn't need it afterwards.
  /// @return This texture.
  /// @throws Error If the texture can't be created.
  Texture& create_from_surface(Renderer& renderer, const Surface& surface);
  /// Draws text into the texture. It replaces what the texture had before.
  ///
  /// @param renderer The renderer that will draw it.
  /// @param font The font and size to use.
  /// @param text The text, which can't be empty.
  /// @param color The color of the letters. The background is transparent.
  /// @return This texture.
  /// @throws Error If the text can't be drawn.
  Texture& update_text(Renderer& renderer, Font& font, const std::string& text, SDL_Color color);
  /// Frees the image now, which leaves the texture empty.
  void destroy();
  /// SDL's own texture, or null if this one is empty.
  ///
  /// It's only for passing to SDL functions. This object still owns it, so don't free it.
  SDL_Texture* get_texture() const;
  /// How wide the image is, in pixels, or 0 if the texture is empty.
  int get_width() const;
  /// How tall the image is, in pixels, or 0 if the texture is empty.
  int get_height() const;

private:
  UniquePtr<SDL_Texture, SDL_DestroyTexture> texture_;
};

} // namespace SDLWrap

#endif // TEXTURE_H_
