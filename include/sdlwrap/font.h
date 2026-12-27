#ifndef FONT_H_
#define FONT_H_

#include <SDL_ttf.h>

#include <string>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

class Surface;

/// A font in one size, for turning text into images. It needs SDL::init_TTF() first.
class Font {
public:
  /// Creates an empty font. Load a file into it before using it.
  Font() = default;
  /// Opens a font file, like load_from_file().
  Font(const std::string& path, int font_size, long index = 0);

  /// Opens a font file. It replaces the font this had before.
  ///
  /// @param path The file, relative to the folder the game runs from.
  /// @param font_size The size, in points.
  /// @param index Which font to use, for files that hold several. The first one is 0.
  /// @return This font.
  /// @throws Error If the file can't be opened.
  Font& load_from_file(const std::string& path, int font_size, long index = 0);
  /// SDL_ttf's own font.
  ///
  /// It's only for passing to SDL functions. This object still owns it, so don't free it.
  TTF_Font* get_font() const;
  /// The current style: `TTF_STYLE_` flags combined, like bold and italic.
  int get_style() const;
  /// Changes the style of the text it draws from now on.
  ///
  /// @param style `TTF_STYLE_` flags, like `TTF_STYLE_BOLD | TTF_STYLE_ITALIC`.
  /// @return This font.
  Font& set_style(int style = TTF_STYLE_NORMAL);
  /// Draws text quickly, with rough edges.
  ///
  /// @param text The text, which can't be empty.
  /// @param fg The color of the letters. The background is transparent.
  /// @return An image that is just big enough for the text.
  /// @throws Error If the text can't be drawn.
  Surface render_text_solid(const std::string& text, SDL_Color fg) const;
  /// Draws text with smooth edges, which is slower.
  ///
  /// @param text The text, which can't be empty.
  /// @param fg The color of the letters. The background is transparent.
  /// @return An image that is just big enough for the text.
  /// @throws Error If the text can't be drawn.
  Surface render_text_blended(const std::string& text, SDL_Color fg) const;

private:
  UniquePtr<TTF_Font, TTF_CloseFont> font_;
};

} // namespace SDLWrap

#endif // FONT_H_
