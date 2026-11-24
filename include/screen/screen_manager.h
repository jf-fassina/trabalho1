// DONE:
#ifndef _SCREEN_MANAGER_H
#define _SCREEN_MANAGER_H

#include <game/game.h>
#include <game/loader.h>
#include <game/settings.h>
#include <render/renderer.h>
#include <reused.h>
#include <save/save_manager.h>
#include <screen/screen.h>

// Stack of open screens, plus the objects they share. push/pop/replaceAll
// take effect between frames, so a screen can close itself from inside its
// own handleInput.
class ScreenManager {
private:
  Game& game;
  Renderer& renderer;
  Settings& settings;
  SaveManager& save_manager;
  Loader& loader;

  std::vector<std::unique_ptr<Screen>> screens; // back() = top
  std::vector<std::unique_ptr<Screen>> to_push;
  int to_pop = 0;
  bool clear_all = false;
  bool quit = false;

  void applyChanges();
  Screen* top() const;

public:
  ScreenManager(Game& game, Renderer& renderer, Settings& settings,
                SaveManager& save_manager, Loader& loader);

  void push(std::unique_ptr<Screen> screen);
  void pop();
  void replaceAll(std::unique_ptr<Screen> screen); // e.g. title -> game
  void requestQuit();
  bool isQuitting() const; // quit asked, or no screen left

  void handleInput(const Input& input); // to the top screen
  void update(float dt);                // top screen, then the game world
  void render();                        // top screen and what it overlays

  Game& getGame();
  Renderer& getRenderer();
  Settings& getSettings();
  SaveManager& getSaveManager();
  Loader& getLoader();
};
#endif
