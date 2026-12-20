#ifndef FONT_H_
#define FONT_H_

#include <SDL_ttf.h>

#include <string>

#include "sdlwrap/deleter.h"

namespace SDLWrap {

class Surface;

class Font {
public:
  Font(const std::string& path, int font_size, long index = 0);

  Font& load_from_file(const std::string& path, int font_size, long index = 0);
  TTF_Font* get_font() const;
  int get_style() const;
  Font& set_style(int style = TTF_STYLE_NORMAL);
  Surface render_text_solid(const std::string& text, SDL_Color fg) const;
  Surface render_text_blended(const std::string& text, SDL_Color fg) const;

private:
  UniquePtr<TTF_Font, TTF_CloseFont> font_;
};

} // namespace SDLWrap

#endif // FONT_H_
