// DONE:
#ifndef _UI_KIT_H
#define _UI_KIT_H

#include <render/color.h>
#include <reused.h>

struct SDL_Renderer;
struct SDL_Texture;
struct SDL_FRect;
struct TTF_Font;

enum class Font {
  Tiny,
  Label,
  Menu,
  Title,
  Value,
  Desc,
  Dialogue,
  Display,
  Body,
  COUNT
};

// Drawing primitives of the "Gaucho RPG - UI Kit". t = edge thickness: 1 at
// the HUD scale, 3 at the kit's 3x menu scale.
class UIKit {
private:
  static constexpr size_t MAX_CACHED_TEXTS = 512;

  SDL_Renderer* renderer = nullptr;
  TTF_Font* fonts[static_cast<int>(Font::COUNT)] = {};
  std::map<std::string, SDL_Texture*> textures; // sprites, by relative path
  std::map<std::string, SDL_Texture*> text_cache;

  static const char* fontFile(Font font);
  static float fontSize(Font font);
  static std::string assetPath(const std::string& relative);
  static SDL_FRect rect(int x, int y, int w, int h);

  TTF_Font* fontOf(Font font) const;
  // wrap > 0: wrap at wrap px, lines centered when center is set
  SDL_Texture* textTexture(Font font, const std::string& text, Color color,
                           int wrap = 0, bool center = false);
  void framedPanel(int x, int y, int w, int h, int t, Color inner, Color bg);

public:
  UIKit() = default;
  ~UIKit();
  UIKit(const UIKit&) = delete;
  UIKit& operator=(const UIKit&) = delete;

  bool init(SDL_Renderer* renderer); // loads the fonts, needs TTF_Init done
  void shutdown();

  // ASCII and Latin-1 accents (UTF-8 C3 xx) to upper case: the pixel font
  // is all caps.
  static std::string upper(std::string s);

  // sprite from assets/ (path relative to assets/), cached
  SDL_Texture* sprite(const std::string& path);

  void fillRect(int x, int y, int w, int h, Color c);
  // Texture region src_* -> dst rectangle, nearest-neighbor.
  void blit(SDL_Texture* tex, int src_x, int src_y, int src_w, int src_h, int x,
            int y, int w, int h);
  void blit(const std::string& path, int x, int y, int w, int h);

  // t px outline + gold-brown edge + t px outline + inner border + bg
  void panel(int x, int y, int w, int h, int t = 1);
  // Same frame on parchment, for narration (dark text on it).
  void parchment(int x, int y, int w, int h, int t = 1);
  // Portrait frame: t px outline + gold-brown edge, dark brown bg.
  void portraitFrame(int x, int y, int w, int h, int t = 1);
  // Gold name tag (h px tall) with the text centered; returns its width.
  int nameTag(int x, int y, int h, Font font, const std::string& name,
              int t = 1);
  // Kit button, BUTTON_H px tall: brown with light top / dark bottom edge,
  // gold when selected.
  static constexpr int BUTTON_H = 42;
  void button(int x, int y, const std::string& label, bool selected);
  int buttonWidth(const std::string& label);
  // Filled triangle pointing right (dir > 0) or left, w px wide, h px tall.
  void arrow(int x, int y, int w, int h, int dir, Color c);
  // Filled triangle pointing down, w px wide, h px tall.
  void arrowDown(int x, int y, int w, int h, Color c);
  // Inventory slot; selected = gold ring.
  void slot(int x, int y, int w, int h, bool selected = false, int t = 1);
  // Stat bar filled value/max, with fill color and top highlight.
  void bar(int x, int y, int w, int h, unsigned int value, unsigned int max,
           Color fill, Color light, int t = 1);

  void text(Font font, const std::string& str, int x, int y, Color color,
            bool shadow = false);
  // Text wrapped at w px, lines left-aligned or centered in w.
  void textWrapped(Font font, const std::string& str, int x, int y, int w,
                   Color color, bool center = false);
  // Text with a t px outline all around (floating damage/heal numbers).
  void outlinedText(Font font, const std::string& str, int x, int y,
                    Color color, int t = 1);
  // Title logo: gold letters over a brown step and a black outline.
  void titleText(const std::string& str, int x, int y);
  // Cream speech bubble whose tail points down at (tail_x, bottom); x, y is
  // the bubble's top-left corner.
  void bubble(Font font, int x, int y, const std::string& str, int tail_x,
              int t = 1);
  int textWidth(Font font, const std::string& str);
  int lineHeight(Font font);
};
#endif
