// DONE:
#ifndef _TEXT_BOX_VIEW_H
#define _TEXT_BOX_VIEW_H

#include <render/renderer.h>
#include <render/ui_kit.h>

// Text boxes (the kit's Textboxes board), drawn over the current screen on
// the 960x540 menu canvas. Portraits are paths relative to assets/.
class TextBoxView {
private:
  static constexpr int T = 3; // kit scale
  static constexpr int MARGIN = 24;
  static constexpr int PAD = 24;
  static constexpr int BOX_H = 168;
  static constexpr int BOX_Y = Renderer::MENU_H - MARGIN - BOX_H;
  static constexpr int PORTRAIT = 120;
  static constexpr int TEXT_X = PAD + PORTRAIT + PAD; // from the box's left
  static constexpr int CHOICES_W = 324;
  static constexpr int CHOICE_H = 36;
  static constexpr int TAG_H = 30;

  UIKit& ui;

public:
  explicit TextBoxView(UIKit& ui);

  // Dialogue at the bottom; more = gold arrow (there is a next page). With
  // choices the box narrows and the options sit at its right.
  void dialogue(const std::string& speaker, const std::string& portrait,
                const std::string& text, bool more,
                const std::vector<std::string>& choices = {}, int selected = 0);
  // Parchment box, centered text, at the bottom.
  void narration(const std::string& text);
  // Top-right notice, e.g. "ITEM OBTIDO" / "Cuia de Mate x1"; icon = index in
  // sprites/ui/icons_16.png, -1 for none.
  void toast(const std::string& title, const std::string& text, int icon = -1);
};
#endif
