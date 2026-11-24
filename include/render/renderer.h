// DONE:
#ifndef _RENDERER_H
#define _RENDERER_H

#include <game/settings.h>
#include <render/ui_kit.h>
#include <reused.h>

struct SDL_Window;
struct SDL_Renderer;

// The window and its frames. Screens draw through getUI() after choosing
// the logical size of their canvas with setLogical().
class Renderer {
public:
  // Menu screens use the kit's 3x scale: 320x180 drawn at 960x540.
  static constexpr int MENU_W = 960;
  static constexpr int MENU_H = 540;

private:
  SDL_Window* window = nullptr;
  SDL_Renderer* sdl_renderer = nullptr;
  UIKit ui;
  unsigned int fps_cap = 0; // 0 = unlimited
  uint64_t last_frame_ns = 0;

public:
  Renderer() = default;
  ~Renderer();
  Renderer(const Renderer&) = delete;
  Renderer& operator=(const Renderer&) = delete;

  bool init(const char* title, int width, int height);
  void shutdown();

  void applySettings(const Settings& settings); // size, vsync, fps cap
  void beginFrame();
  void endFrame();
  bool saveScreenshot(const char* path); // call after drawing, before endFrame

  // logical canvas size of the next draws (letterboxed into the window)
  void setLogical(int w, int h);
  // window pixel -> logical canvas point of the last setLogical
  void windowToLogical(float wx, float wy, float& x, float& y) const;

  UIKit& getUI();
};
#endif
