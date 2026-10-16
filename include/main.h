#ifndef _MAIN_H
#define _MAIN_H

#include <game/game.h>
#include <game/loader.h>
#include <render/renderer.h>
#include <reused.h>
#include <save/save_manager.h>

class Main {
private:
  Game game;
  SaveManager save_manager;
  Loader loader;
  Renderer renderer;

public:
  void main(int argc, char** argv);
  void run();
};
#endif
