// DONE:
#ifndef _SCREEN_H
#define _SCREEN_H

#include <input/input.h>

class Renderer;
class ScreenManager;

// One screen of the game (title, map, bag, battle, options). The
// ScreenManager keeps them in a stack: the top one gets the input, and
// overlays are drawn over the screens below them.
class Screen {
protected:
  ScreenManager& manager;

public:
  explicit Screen(ScreenManager& manager);
  virtual ~Screen() = default;
  Screen(const Screen&) = delete;
  Screen& operator=(const Screen&) = delete;

  virtual void handleInput(const Input& input) = 0;
  virtual void render(Renderer& renderer) = 0;
  // Called every frame while this screen is on top.
  virtual void update(float dt);

  // Drawn over the screen below it (which is drawn first).
  virtual bool isOverlay() const;
  // The game world stands still while this screen is on top.
  virtual bool pausesGame() const;
};
#endif
