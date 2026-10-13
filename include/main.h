#ifndef _MAIN_H
#define _MAIN_H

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
