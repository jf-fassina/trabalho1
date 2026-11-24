// DONE:
#include <render/sprite_catalog.h>
#include <render/text_box_view.h>

TextBoxView::TextBoxView(UIKit& ui) : ui(ui) {}

void TextBoxView::dialogue(const std::string& speaker,
                           const std::string& portrait, const std::string& text,
                           bool more, const std::vector<std::string>& choices,
                           int selected) {
  const int x = MARGIN;
  const int full_w = Renderer::MENU_W - 2 * MARGIN;
  const int w = choices.empty() ? full_w : full_w - CHOICES_W - 36;
  ui.panel(x, BOX_Y, w, BOX_H, T);

  ui.portraitFrame(x + PAD, BOX_Y + PAD, PORTRAIT, PORTRAIT, T);
  ui.blit(portrait, x + PAD + 12, BOX_Y + PAD + 12, 96, 96);
  if (!speaker.empty())
    ui.nameTag(x + TEXT_X, BOX_Y - 12, TAG_H, Font::Label,
               UIKit::upper(speaker), T);

  ui.textWrapped(Font::Dialogue, text, x + TEXT_X, BOX_Y + PAD + 6,
                 w - TEXT_X - PAD, Palette::TEXT);
  if (more && choices.empty())
    ui.arrowDown(x + w - 30 - 18, BOX_Y + BOX_H - 24 - 12, 18, 12,
                 Palette::GOLD);

  if (choices.empty())
    return;
  // options panel, bottom-aligned with the box (grows up past 4 options)
  const int n = static_cast<int>(choices.size());
  const int ch = std::max(BOX_H, 2 * 18 + n * CHOICE_H);
  const int cx = x + full_w - CHOICES_W, cy = BOX_Y + BOX_H - ch;
  ui.panel(cx, cy, CHOICES_W, ch, T);
  const int row_x = cx + 15, row_w = CHOICES_W - 30;
  const int text_dy = (CHOICE_H - ui.lineHeight(Font::Dialogue)) / 2;
  for (int i = 0; i < n; ++i) {
    const int ry = cy + (ch - n * CHOICE_H) / 2 + i * CHOICE_H;
    bool sel = i == selected;
    if (sel) {
      ui.fillRect(row_x, ry, row_w, CHOICE_H, Palette::PANEL_INNER);
      ui.arrow(row_x + 9, ry + 9, 12, 18, 1, Palette::GOLD);
    }
    ui.text(Font::Dialogue, choices[i], row_x + 32, ry + text_dy,
            sel ? Palette::GOLD : Palette::TEXT);
  }
}

void TextBoxView::narration(const std::string& text) {
  const int w = 552, h = 114;
  const int x = (Renderer::MENU_W - w) / 2, y = Renderer::MENU_H - MARGIN - h;
  ui.parchment(x, y, w, h, T);
  ui.textWrapped(Font::Dialogue, text, x + 27, y + 21, w - 2 * 27,
                 Palette::BROWN_DARK, true);
}

void TextBoxView::toast(const std::string& title, const std::string& text,
                        int icon) {
  const int w = 324, h = 84;
  const int x = Renderer::MENU_W - MARGIN - w, y = MARGIN;
  ui.panel(x, y, w, h, T);
  int tx = x + 21;
  if (icon >= 0) {
    const int iy = y + (h - 48) / 2;
    ui.portraitFrame(tx, iy, 48, 48, T);
    ui.blit(ui.sprite(SpriteCatalog::ICONS), icon * 16, 0, 16, 16, tx, iy, 48,
            48);
    tx += 48 + 15;
  }
  ui.text(Font::Tiny, UIKit::upper(title), tx, y + 18, Palette::GOLD);
  ui.text(Font::Dialogue, text, tx, y + 34, Palette::TEXT);
}
