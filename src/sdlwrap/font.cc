#include "sdlwrap/font.h"

#include "log.h"
#include "sdlwrap/error.h"
#include "sdlwrap/surface.h"

namespace SDLWrap {

Font::Font(const std::string& path, int font_size, long index) {
  load_from_file(path, font_size, index);
}

Font& Font::load_from_file(const std::string& path, int font_size, long index) {
  // reset() closes the font we held before, if any
  font_.reset(TTF_OpenFontIndex(path.c_str(), font_size, index));
  if (font_ == nullptr)
    throw Error("TTF_OpenFontIndex failed for " + path);
  LOG_DEBUG("Font was successfully loaded");
  return *this;
}

TTF_Font* Font::get_font() const { return font_.get(); }

int Font::get_style() const { return TTF_GetFontStyle(font_.get()); }

Font& Font::set_style(int style) {
  TTF_SetFontStyle(font_.get(), style);
  return *this;
}

Surface Font::render_text_solid(const std::string& text, SDL_Color fg) const {
  SDL_Surface* surface = TTF_RenderText_Solid(font_.get(), text.c_str(), fg);
  if (surface == nullptr)
    throw Error("TTF_RenderText_Solid failed");
  return Surface(surface);
}

Surface Font::render_text_blended(const std::string& text, SDL_Color fg) const {
  SDL_Surface* surface = TTF_RenderText_Blended(font_.get(), text.c_str(), fg);
  if (surface == nullptr)
    throw Error("TTF_RenderText_Blended failed");
  return Surface(surface);
}

} // namespace SDLWrap
