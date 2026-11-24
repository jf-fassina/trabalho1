// DONE:
#ifndef _SETTINGS_SCREEN_H
#define _SETTINGS_SCREEN_H

#include <screen/screen.h>

class UIKit;

// OPÇÕES: tabs ÁUDIO / VÍDEO, their rows, then VOLTAR, PADRÃO and SAIR. Drawn over
// the title screen or the paused game.
class SettingsScreen : public Screen {
private:
  // What a point of the screen hits.
  class Hit {
  public:
    enum Kind { NONE, TAB, ROW, BUTTON };

  private:
    Kind kind;
    int index; // tab / row / button (0 = VOLTAR, 1 = PADRÃO, 2 = SAIR)
    int dir;   // ROW: -1 left half of the value, +1 right half, 0 label

  public:
    Hit(Kind kind = NONE, int index = 0, int dir = 0);
    Kind getKind() const;
    int getIndex() const;
    int getDir() const;
  };

  bool over_title; // opened from the title screen
  int tab = 0;
  int selected = 0; // row in the tab, then VOLTAR, PADRÃO, SAIR

  Hit hit(UIKit& ui, float x, float y) const;
  void close();

public:
  SettingsScreen(ScreenManager& manager, bool over_title, int tab = 0);

  void handleInput(const Input& input) override;
  void render(Renderer& renderer) override;
  bool isOverlay() const override;
};
#endif
