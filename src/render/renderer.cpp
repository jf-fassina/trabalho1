// DONE:
#include <render/renderer.h>

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

Renderer::~Renderer() { shutdown(); }

bool Renderer::init(const char* title, int width, int height) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return false;
  }
  if (!SDL_CreateWindowAndRenderer(title, width, height, 0, &window,
                                   &sdl_renderer)) {
    SDL_Log("SDL_CreateWindowAndRenderer failed: %s", SDL_GetError());
    SDL_Quit();
    return false;
  }
  SDL_SetRenderVSync(sdl_renderer, 1);
  setLogical(MENU_W, MENU_H); // each screen sets its own before drawing
  if (!TTF_Init()) {
    SDL_Log("TTF_Init failed: %s", SDL_GetError());
    shutdown();
    return false;
  }
  if (!ui.init(sdl_renderer)) {
    shutdown();
    return false;
  }
  return true;
}

void Renderer::shutdown() {
  ui.shutdown();
  if (TTF_WasInit())
    TTF_Quit();
  if (sdl_renderer)
    SDL_DestroyRenderer(sdl_renderer);
  if (window)
    SDL_DestroyWindow(window);
  if (sdl_renderer || window)
    SDL_Quit();
  sdl_renderer = nullptr;
  window = nullptr;
}

void Renderer::applySettings(const Settings& settings) {
  if (!window || !sdl_renderer)
    return;
  SDL_SetWindowSize(window, settings.width(), settings.height());
  SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
  SDL_SetRenderVSync(sdl_renderer, settings.isVsync() ? 1 : 0);
  fps_cap = settings.getFpsCap();
}

void Renderer::beginFrame() {
  SDL_SetRenderDrawColor(sdl_renderer, 0x18, 0x10, 0x14, 255);
  SDL_RenderClear(sdl_renderer);
}

void Renderer::endFrame() {
  SDL_RenderPresent(sdl_renderer);
  if (fps_cap > 0) {
    const uint64_t frame_ns = 1000000000ULL / fps_cap;
    uint64_t now = SDL_GetTicksNS();
    if (last_frame_ns != 0 && now - last_frame_ns < frame_ns)
      SDL_DelayPrecise(frame_ns - (now - last_frame_ns));
  }
  last_frame_ns = SDL_GetTicksNS();
}

bool Renderer::saveScreenshot(const char* path) {
  SDL_Surface* surface = SDL_RenderReadPixels(sdl_renderer, nullptr);
  if (!surface) {
    SDL_Log("SDL_RenderReadPixels failed: %s", SDL_GetError());
    return false;
  }
  bool ok = SDL_SavePNG(surface, path);
  if (!ok)
    SDL_Log("SDL_SavePNG(%s) failed: %s", path, SDL_GetError());
  SDL_DestroySurface(surface);
  return ok;
}

void Renderer::setLogical(int w, int h) {
  SDL_SetRenderLogicalPresentation(sdl_renderer, w, h,
                                   SDL_LOGICAL_PRESENTATION_LETTERBOX);
}

void Renderer::windowToLogical(float wx, float wy, float& x, float& y) const {
  if (!SDL_RenderCoordinatesFromWindow(sdl_renderer, wx, wy, &x, &y)) {
    x = wx;
    y = wy;
  }
}

UIKit& Renderer::getUI() { return this->ui; }
