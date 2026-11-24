// DONE:
#ifndef _HUD_VIEW_H
#define _HUD_VIEW_H

#include <game/game.h>
#include <render/ui_kit.h>

// The in-game HUD (the kit's HUD board): the tile view at the left and the
// character, equipment, minimap and hotbar panels at the right. Drawn on a
// 1x canvas: one canvas pixel is one window pixel, sprites keep 32 px.
class HudView {
public:
  // the HUD plus a 10 px margin all around
  static constexpr int CANVAS_W = 818;
  static constexpr int CANVAS_H = 508;

private:
  static constexpr int MARGIN = 10; // around the HUD and between panels
  static constexpr int TILE_PX = 32;

  // game view: a grid of tiles inside the left panel
  static constexpr int VIEW_COLS = 15, VIEW_ROWS = 15; // square
  static constexpr int VIEW_W = VIEW_COLS * TILE_PX;   // 480
  static constexpr int VIEW_H = VIEW_ROWS * TILE_PX;   // 480
  static constexpr int VIEW_PANEL_W = VIEW_W + 8, VIEW_PANEL_H = VIEW_H + 8;
  static constexpr int COL_W = 300; // right column
  static constexpr int VIEW_PANEL_X = MARGIN, VIEW_PANEL_Y = MARGIN;
  static constexpr int VIEW_X = VIEW_PANEL_X + 4, VIEW_Y = VIEW_PANEL_Y + 4;
  static_assert(MARGIN + VIEW_PANEL_W + MARGIN + COL_W + MARGIN == CANVAS_W,
                "update HudView::CANVAS_W");
  static_assert(MARGIN + VIEW_PANEL_H + MARGIN == CANVAS_H,
                "update HudView::CANVAS_H");
  // player stands here in the view (column, row)
  static constexpr int PLAYER_COL = VIEW_COLS / 2;
  static constexpr int PLAYER_ROW = VIEW_ROWS / 2 + 2;

  // right column, as tall as the view panel
  static constexpr int COL_X = VIEW_PANEL_X + VIEW_PANEL_W + MARGIN;
  static constexpr int COL_BOTTOM = VIEW_PANEL_Y + VIEW_PANEL_H;
  static constexpr int CHAR_Y = MARGIN, CHAR_H = 84;
  static constexpr int EQUIP_Y = CHAR_Y + CHAR_H + MARGIN, EQUIP_H = 108;
  static constexpr int HOTBAR_H = 84;
  static constexpr int HOTBAR_Y = COL_BOTTOM - HOTBAR_H;
  static constexpr int MAP_Y = EQUIP_Y + EQUIP_H + MARGIN;
  static constexpr int MAP_H = HOTBAR_Y - MARGIN - MAP_Y;

  static constexpr int SLOT = 36; // 32 px sprite + 2 px padding

  UIKit& ui;

  void renderMap(const GameMap& game_map, const Player& player);
  void renderPlayer();
  void renderCharacterPanel(const Player& player);
  void renderEquipmentPanel(const Player& player);
  void renderMinimapPanel();
  void renderHotbarPanel();

public:
  explicit HudView(UIKit& ui);

  void render(const Game& game); // on the CANVAS_W x CANVAS_H canvas
  // World tile under a canvas point of the game view; false outside it.
  bool tileAt(const Player& player, float x, float y, int& tx, int& ty) const;
};
#endif
