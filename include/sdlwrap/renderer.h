#ifndef RENDERER_H_
#define RENDERER_H_

#include <SDL.h>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

class Window;
class Texture;

/// Draws textures in a window.
///
/// Nothing shows until present(). Every function returns the renderer, so calls can be chained.
class Renderer {
public:
  /// Creates the renderer for a window.
  ///
  /// @param window The window to draw in. It must outlive the renderer.
  /// @param index Which of SDL's drivers to use, or -1 for the first one that supports the flags.
  /// @param flags SDL's renderer flags, like `SDL_RENDERER_ACCELERATED`.
  /// @throws Error If the renderer can't be created.
  Renderer(Window& window, int index, uint32_t flags);

  /// SDL's own renderer.
  ///
  /// It's only for passing to SDL functions. This object still owns it, so don't free it.
  SDL_Renderer* get_renderer() const;

  /// Draws a picture of a fixed size from now on, and scales it to the window.
  ///
  /// The picture keeps its shape, so there can be bars next to it. Everything that is drawn is
  /// placed and measured in the picture's pixels, whatever the window's size is.
  ///
  /// @param width How wide the picture is.
  /// @param height How tall the picture is.
  /// @throws Error If SDL can't do it.
  void set_logical_size(int width, int height);

  /// Fills the whole window with the drawing color, which is black unless something changes it.
  Renderer& clear();
  /// Draws part of a texture, stretched to fit. If that fails, it only logs an error.
  ///
  /// @param texture The texture to draw.
  /// @param src The part of the texture to draw, in texture pixels.
  /// @param dst Where to draw it, and how big, in window pixels.
  Renderer& copy(const Texture& texture, const SDL_Rect& src, const SDL_Rect& dst);
  /// Draws a whole texture over the whole window. If that fails, it only logs an error.
  Renderer& copy(const Texture& texture);
  /// Shows everything that was drawn since the last time.
  Renderer& present();

private:
  UniquePtr<SDL_Renderer, SDL_DestroyRenderer> renderer_;
  // What everything is drawn on before it's scaled to the window. It's empty until
  // set_logical_size, and it's declared after renderer_, so it's destroyed first
  UniquePtr<SDL_Texture, SDL_DestroyTexture> picture_;
};

} // namespace SDLWrap

#endif // RENDERER_H_
