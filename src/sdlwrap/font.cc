#include "sdlwrap/font.h"

#include "log.h"
#include "sdlwrap/surface.h"

namespace SDLWrap {

Font::Font(const std::string& path, int font_size, long index) {
  load_from_file(path, font_size, index);
}

bool Font::load_from_file(const std::string& path, int font_size, long index) {
  // reset() closes the font we held before, if any
  font_.reset(TTF_OpenFontIndex(path.c_str(), font_size, index));
  if (font_ == nullptr) {
    CORE_ERROR("Failed to load font. Error: {}", TTF_GetError());
    // TODO: Exception?
    return false;
  }
  CORE_DEBUG("Font was successfully loaded");
  return true;
}

TTF_Font* Font::get_font() const { return font_.get(); }

int Font::get_style() const { return TTF_GetFontStyle(font_.get()); }

Font& Font::set_style(int style) {
  TTF_SetFontStyle(font_.get(), style);
  return *this;
}

Surface Font::render_text_solid(const std::string& text, SDL_Color fg) {
  SDL_Surface* surface = TTF_RenderText_Solid(font_.get(), text.c_str(), fg);
  if (surface == nullptr) {
    CORE_ERROR("Failed to render surface. Error: {}", TTF_GetError());
    // TODO: Exception?
  }
  return Surface(surface);
}

Surface Font::render_text_blended(const std::string& text, SDL_Color fg) {
  SDL_Surface* surface = TTF_RenderText_Blended(font_.get(), text.c_str(), fg);
  if (surface == nullptr) {
    CORE_ERROR("Failed to render surface. Error: {}", TTF_GetError());
    // TODO: Exception?
  }
  return Surface(surface);
}

} // namespace SDLWrap
