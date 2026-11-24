// REFAC: add Main::parseArgs
#ifndef _MAIN_H
#define _MAIN_H

#include <game/game.h>
#include <game/loader.h>
#include <game/settings.h>
#include <input/input_manager.h>
#include <render/renderer.h>
#include <reused.h>
#include <save/save_manager.h>
#include <screen/screen_manager.h>

// The application: owns the shared objects and runs the frame loop
// (input -> update -> draw) over the screen stack.
class Main {
private:
  Game game;
  SaveManager save_manager;
  Loader loader;
  Renderer renderer;
  Settings settings;
  InputManager input_manager;
  ScreenManager screens; // last: refers to the members above

public:
  Main();
  void main(int argc, char** argv);
  void run();
};
#endif
