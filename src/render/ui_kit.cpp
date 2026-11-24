// DONE:
#include <render/ui_kit.h>

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

UIKit::~UIKit() { shutdown(); }

const char* UIKit::fontFile(Font font) {
  switch (font) {
  case Font::Dialogue:
  case Font::Body:
    // VT323: the kit's dialogue font, mixed case
    return "assets/fonts/VT323-Regular.ttf";
  default:
    // Silkscreen: native 8 px, so crisp at 8, 16, 24... (all caps look)
    return "assets/fonts/Silkscreen-Regular.ttf";
  }
}

float UIKit::fontSize(Font font) {
  switch (font) {
  case Font::Tiny: // HUD labels
    return 8;
  case Font::Title:
    return 24;
  case Font::Dialogue: // text boxes, at the 3x menu scale
    return 28;
  case Font::Display: // title screen logo
    return 72;
  case Font::Body: // descriptions and stats, at the 3x menu scale
    return 22;
  default: // Label, Menu, Value, Desc
    return 16;
  }
}

// assets/ is copied next to the executable by CMake
std::string UIKit::assetPath(const std::string& relative) {
  const char* base = SDL_GetBasePath();
  return std::string(base ? base : "") + relative;
}

SDL_FRect UIKit::rect(int x, int y, int w, int h) {
  return {static_cast<float>(x), static_cast<float>(y), static_cast<float>(w),
          static_cast<float>(h)};
}

TTF_Font* UIKit::fontOf(Font font) const {
  return fonts[static_cast<int>(font)];
}

bool UIKit::init(SDL_Renderer* sdl_renderer) {
  renderer = sdl_renderer;
  for (int i = 0; i < static_cast<int>(Font::COUNT); ++i) {
    const Font font = static_cast<Font>(i);
    std::string path = assetPath(fontFile(font));
    fonts[i] = TTF_OpenFont(path.c_str(), fontSize(font));
    if (!fonts[i]) {
      SDL_Log("TTF_OpenFont(%s) failed: %s", path.c_str(), SDL_GetError());
      shutdown();
      return false;
    }
    TTF_SetFontHinting(fonts[i], TTF_HINTING_MONO); // pixel font: no smoothing
  }
  return true;
}

void UIKit::shutdown() {
  for (auto& [key, tex] : text_cache)
    SDL_DestroyTexture(tex);
  text_cache.clear();
  for (auto& [key, tex] : textures)
    if (tex)
      SDL_DestroyTexture(tex);
  textures.clear();
  for (TTF_Font*& f : fonts) {
    if (f)
      TTF_CloseFont(f);
    f = nullptr;
  }
  renderer = nullptr;
}

std::string UIKit::upper(std::string s) {
  for (size_t i = 0; i < s.size(); ++i) {
    unsigned char c = static_cast<unsigned char>(s[i]);
    if (c >= 'a' && c <= 'z') {
      s[i] = static_cast<char>(c - 'a' + 'A');
    } else if (c == 0xC3 && i + 1 < s.size()) {
      unsigned char d = static_cast<unsigned char>(s[i + 1]);
      if (d >= 0xA0 && d <= 0xBE && d != 0xB7) // a-grave .. y-acute, not '/'
        s[i + 1] = static_cast<char>(d - 0x20);
      ++i;
    }
  }
  return s;
}

SDL_Texture* UIKit::sprite(const std::string& path) {
  auto found = textures.find(path);
  if (found != textures.end())
    return found->second;

  std::string full = assetPath("assets/" + path);
  SDL_Texture* tex = nullptr;
  if (SDL_Surface* surface = SDL_LoadPNG(full.c_str())) {
    tex = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    if (tex)
      SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST);
  }
  if (!tex)
    SDL_Log("sprite(%s) failed: %s", full.c_str(), SDL_GetError());
  textures[path] = tex; // cache failures too, so the log fires once
  return tex;
}

void UIKit::fillRect(int x, int y, int w, int h, Color c) {
  SDL_SetRenderDrawBlendMode(renderer, c.isOpaque() ? SDL_BLENDMODE_NONE
                                                    : SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(renderer, c.getR(), c.getG(), c.getB(), c.getA());
  SDL_FRect r = rect(x, y, w, h);
  SDL_RenderFillRect(renderer, &r);
}

void UIKit::blit(SDL_Texture* tex, int sx, int sy, int sw, int sh, int x, int y,
                 int w, int h) {
  if (!tex)
    return;
  SDL_FRect src = rect(sx, sy, sw, sh);
  SDL_FRect dst = rect(x, y, w, h);
  SDL_RenderTexture(renderer, tex, &src, &dst);
}

void UIKit::blit(const std::string& path, int x, int y, int w, int h) {
  SDL_Texture* tex = sprite(path);
  if (!tex)
    return;
  SDL_FRect dst = rect(x, y, w, h);
  SDL_RenderTexture(renderer, tex, nullptr, &dst);
}

void UIKit::framedPanel(int x, int y, int w, int h, int t, Color inner,
                        Color bg) {
  fillRect(x - t, y - t, w + 2 * t, h + 2 * t, Palette::OUTLINE);
  fillRect(x, y, w, h, Palette::PANEL_EDGE);
  fillRect(x + t, y + t, w - 2 * t, h - 2 * t, Palette::OUTLINE);
  fillRect(x + 2 * t, y + 2 * t, w - 4 * t, h - 4 * t, inner);
  fillRect(x + 3 * t, y + 3 * t, w - 6 * t, h - 6 * t, bg);
}

void UIKit::panel(int x, int y, int w, int h, int t) {
  framedPanel(x, y, w, h, t, Palette::PANEL_INNER, Palette::PANEL_BG);
}

void UIKit::parchment(int x, int y, int w, int h, int t) {
  framedPanel(x, y, w, h, t, Palette::TEXT_DIM, Palette::PARCHMENT);
}

void UIKit::portraitFrame(int x, int y, int w, int h, int t) {
  fillRect(x - t, y - t, w + 2 * t, h + 2 * t, Palette::OUTLINE);
  fillRect(x, y, w, h, Palette::PANEL_EDGE);
  fillRect(x + t, y + t, w - 2 * t, h - 2 * t, Palette::BROWN_DARK);
}

int UIKit::nameTag(int x, int y, int h, Font font, const std::string& name,
                   int t) {
  const int w = textWidth(font, name) + 8 * t;
  fillRect(x - t, y - t, w + 2 * t, h + 2 * t, Palette::OUTLINE);
  fillRect(x, y, w, h, Palette::GOLD);
  fillRect(x, y, w, t, Palette::GOLD_LIGHT);
  fillRect(x, y + h - t, w, t, Palette::GOLD_DARK);
  text(font, name, x + 4 * t, y + (h - lineHeight(font)) / 2, Palette::OUTLINE);
  return w;
}

int UIKit::buttonWidth(const std::string& label) {
  return textWidth(Font::Menu, label) + 48;
}

void UIKit::button(int x, int y, const std::string& label, bool selected) {
  const int w = buttonWidth(label), h = BUTTON_H;
  fillRect(x - 3, y - 3, w + 6, h + 6, Palette::OUTLINE);
  fillRect(x, y, w, h, selected ? Palette::GOLD : Palette::BROWN);
  fillRect(x, y, w, 3, selected ? Palette::GOLD_LIGHT : Palette::PANEL_EDGE);
  fillRect(x, y + h - 3, w, 3,
           selected ? Palette::GOLD_DARK : Palette::PANEL_INNER);
  text(Font::Menu, label, x + 24, y + 13,
       selected ? Palette::OUTLINE : Palette::TEXT);
}

void UIKit::arrow(int x, int y, int w, int h, int dir, Color c) {
  for (int i = 0; i < w; ++i) {
    int col_h = std::max(1, h * (w - i) / w);
    int cx = dir > 0 ? x + i : x + w - 1 - i;
    fillRect(cx, y + (h - col_h) / 2, 1, col_h, c);
  }
}

void UIKit::arrowDown(int x, int y, int w, int h, Color c) {
  for (int i = 0; i < h; ++i) {
    int row_w = std::max(1, w * (h - i) / h);
    fillRect(x + (w - row_w) / 2, y + i, row_w, 1, c);
  }
}

void UIKit::slot(int x, int y, int w, int h, bool selected, int t) {
  if (selected) {
    fillRect(x - 2 * t, y - 2 * t, w + 4 * t, h + 4 * t, Palette::OUTLINE);
    fillRect(x - t, y - t, w + 2 * t, h + 2 * t, Palette::GOLD);
  } else {
    fillRect(x - t, y - t, w + 2 * t, h + 2 * t, Palette::OUTLINE);
  }
  fillRect(x, y, w, h, Palette::SLOT_BG);
  fillRect(x, y, w, t, Palette::SLOT_SHADOW);
  fillRect(x, y, t, h, Palette::SLOT_SHADOW);
  if (!selected) {
    fillRect(x, y + h - t, w, t, Palette::SLOT_LIGHT);
    fillRect(x + w - t, y, t, h, Palette::SLOT_LIGHT);
  }
}

void UIKit::bar(int x, int y, int w, int h, unsigned int value,
                unsigned int max, Color fill, Color light, int t) {
  float fraction =
      max == 0 ? 0.0f : static_cast<float>(value) / static_cast<float>(max);
  fraction = std::clamp(fraction, 0.0f, 1.0f);
  fillRect(x - t, y - t, w + 2 * t, h + 2 * t, Palette::OUTLINE);
  int fw = static_cast<int>(w * fraction);
  if (fw > 0) {
    fillRect(x, y, fw, h, fill);
    fillRect(x, y, fw, std::max(1, h / 4), light);
  }
}

SDL_Texture* UIKit::textTexture(Font font, const std::string& str, Color color,
                                int wrap, bool center) {
  std::string key = std::to_string(static_cast<int>(font)) + '|' +
                    std::to_string(color.getR()) + ',' +
                    std::to_string(color.getG()) + ',' +
                    std::to_string(color.getB()) + '|' + std::to_string(wrap) +
                    (center ? "c|" : "|") + str;
  auto found = text_cache.find(key);
  if (found != text_cache.end())
    return found->second;

  if (text_cache.size() >= MAX_CACHED_TEXTS) {
    for (auto& [k, tex] : text_cache)
      SDL_DestroyTexture(tex);
    text_cache.clear();
  }

  SDL_Color fg{color.getR(), color.getG(), color.getB(), color.getA()};
  TTF_Font* f = fontOf(font);
  // Solid = 1-bit glyphs, no anti-aliasing
  SDL_Surface* surface = nullptr;
  if (wrap > 0) {
    TTF_SetFontWrapAlignment(f, center ? TTF_HORIZONTAL_ALIGN_CENTER
                                       : TTF_HORIZONTAL_ALIGN_LEFT);
    surface =
        TTF_RenderText_Solid_Wrapped(f, str.c_str(), str.size(), fg, wrap);
    TTF_SetFontWrapAlignment(f, TTF_HORIZONTAL_ALIGN_LEFT);
  } else {
    surface = TTF_RenderText_Solid(f, str.c_str(), str.size(), fg);
  }
  SDL_Texture* tex = nullptr;
  if (surface) {
    tex = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    if (tex)
      SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST);
  }
  if (tex)
    text_cache[key] = tex;
  return tex;
}

void UIKit::text(Font font, const std::string& str, int x, int y, Color color,
                 bool shadow) {
  if (str.empty())
    return;
  if (shadow) {
    if (SDL_Texture* s = textTexture(font, str, Palette::OUTLINE)) {
      SDL_FRect dst = rect(x + 1, y + 1, s->w, s->h);
      SDL_RenderTexture(renderer, s, nullptr, &dst);
    }
  }
  if (SDL_Texture* t = textTexture(font, str, color)) {
    SDL_FRect dst = rect(x, y, t->w, t->h);
    SDL_RenderTexture(renderer, t, nullptr, &dst);
  }
}

void UIKit::textWrapped(Font font, const std::string& str, int x, int y, int w,
                        Color color, bool center) {
  if (str.empty())
    return;
  if (SDL_Texture* t = textTexture(font, str, color, w, center)) {
    // a centered surface is as wide as its longest line: center it in w
    int dx = center ? (w - t->w) / 2 : 0;
    SDL_FRect dst = rect(x + dx, y, t->w, t->h);
    SDL_RenderTexture(renderer, t, nullptr, &dst);
  }
}

void UIKit::outlinedText(Font font, const std::string& str, int x, int y,
                         Color color, int t) {
  for (int dy : {-t, 0, t})
    for (int dx : {-t, 0, t})
      if (dx != 0 || dy != 0)
        text(font, str, x + dx, y + dy, Palette::OUTLINE);
  text(font, str, x, y, color);
}

void UIKit::titleText(const std::string& str, int x, int y) {
  // the kit's text-shadow stack
  for (int dy : {-3, 0, 3, 6})
    for (int dx : {-3, 0, 3})
      text(Font::Display, str, x + dx, y + dy, Palette::OUTLINE);
  text(Font::Display, str, x, y + 3, Palette::PANEL_EDGE);
  text(Font::Display, str, x, y, Palette::GOLD);
}

void UIKit::bubble(Font font, int x, int y, const std::string& str, int tail_x,
                   int t) {
  const int w = textWidth(font, str) + 24 * t;
  const int h = lineHeight(font) + 12 * t;
  fillRect(x - t, y - t, w + 2 * t, h + 2 * t, Palette::OUTLINE);
  fillRect(x, y, w, h, Palette::TEXT);
  fillRect(x, y + h - t, w, t, Palette::TEXT_DIM);
  // tail: outline triangle, then the cream one over it
  arrowDown(tail_x - 4 * t, y + h + t, 8 * t, 5 * t, Palette::OUTLINE);
  arrowDown(tail_x - 3 * t, y + h, 6 * t, 4 * t - 1, Palette::TEXT);
  text(font, str, x + 12 * t, y + 6 * t, Palette::OUTLINE);
}

int UIKit::textWidth(Font font, const std::string& str) {
  int w = 0, h = 0;
  TTF_GetStringSize(fontOf(font), str.c_str(), str.size(), &w, &h);
  return w;
}

int UIKit::lineHeight(Font font) { return TTF_GetFontLineSkip(fontOf(font)); }
