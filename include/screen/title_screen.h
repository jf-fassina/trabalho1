// DONE:
#ifndef _TITLE_SCREEN_H
#define _TITLE_SCREEN_H

#include <screen/screen.h>

// Title screen: NOVO JOGO, CONTINUAR, OPÇÕES, SAIR.
class TitleScreen : public Screen {
private:
  enum Row { NEW_GAME, CONTINUE, OPTIONS, QUIT, ROW_COUNT };
  static constexpr int ROW_X = 345, ROW_Y = 276, ROW_W = 270, ROW_H = 42;

  int selected = NEW_GAME;

  bool canContinue() const; // a save exists in slot 0
  void step(int dir);       // move the cursor, skipping a disabled row
  void choose();
  int hit(float x, float y) const; // row under the point, or -1

public:
  explicit TitleScreen(ScreenManager& manager);

  void handleInput(const Input& input) override;
  void render(Renderer& renderer) override;
};
#endif
