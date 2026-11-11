#include <render/hud_view.h>
#include <render/sprite_catalog.h>

HudView::HudView(UIKit& ui) : ui(ui) {}

void HudView::render(const Game& game) {
  const Player& player = game.getPlayer();
  renderMap(game.getCurrentMap(), player);
  renderCharacterPanel(player);
  renderEquipmentPanel(player);
  renderMinimapPanel();
  renderHotbarPanel();
}

bool HudView::tileAt(const Player& player, float x, float y, int& tx,
                     int& ty) const {
  if (x < VIEW_X || y < VIEW_Y || x >= VIEW_X + VIEW_W || y >= VIEW_Y + VIEW_H)
    return false;
  int col = static_cast<int>(x - VIEW_X) / TILE_PX;
  int row = static_cast<int>(y - VIEW_Y) / TILE_PX;
  const Position& pp = player.getPos();
  tx = static_cast<int>(std::lround(pp.getX())) + col - PLAYER_COL;
  ty = static_cast<int>(std::lround(pp.getY())) + row - PLAYER_ROW;
  return true;
}

void HudView::renderMap(const GameMap& game_map, const Player& player) {
  // TODO: draw tiles from game_map.getLayout() once Loader builds real maps;
  // until then a fixed room (wall row on top, stone floor, carpet) stands in
  // Loader builds real maps now. Steps:
  // 1. current room: needs the current room id (Game/Position).
  // 2. each view cell (col, row): room x = player x + col - PLAYER_COL,
  //    y = player y + row - PLAYER_ROW; outside the room -> leave black.
  // 3. draw the base floor sprite, then the tile's own sprite (for an
  //    overlay tile, isOverlay(), the floor shows under it).
  // 4. NPCs at their positions, then the player at PLAYER_COL/PLAYER_ROW.
  ui.panel(VIEW_PANEL_X, VIEW_PANEL_Y, VIEW_PANEL_W, VIEW_PANEL_H);
  ui.fillRect(VIEW_X, VIEW_Y, VIEW_W, VIEW_H, Palette::OUTLINE);
  const int carpet_col = PLAYER_COL;
  for (int row = 0; row < VIEW_ROWS; ++row) {
    for (int col = 0; col < VIEW_COLS; ++col) {
      const char* tile = "sprites/tiles/floor_stone.png";
      if (row == 0) {
        tile = "sprites/tiles/wall_stone_face.png";
        if (col % 6 == 3)
          tile = "sprites/tiles/wall_stone_torch.png";
        if (col == carpet_col)
          tile = "sprites/tiles/door_wood_bottom.png";
      } else if (col == carpet_col) {
        tile = "sprites/tiles/floor_rug.png";
      }
      ui.blit(tile, VIEW_X + col * TILE_PX, VIEW_Y + row * TILE_PX, TILE_PX,
              TILE_PX);
    }
  }

  // NPCs are placed relative to the player's position (tile units)
  const Position& pp = player.getPos();
  for (const NPC& npc : game_map.getNPCs()) {
    if (!npc.isAlive())
      continue;
    int col =
        PLAYER_COL +
        static_cast<int>(std::lround(npc.getPosition().getX() - pp.getX()));
    int row =
        PLAYER_ROW +
        static_cast<int>(std::lround(npc.getPosition().getY() - pp.getY()));
    if (col < 0 || col >= VIEW_COLS || row < 0 || row >= VIEW_ROWS)
      continue;
    ui.blit(SpriteCatalog::npc(npc.getType()), VIEW_X + col * TILE_PX,
            VIEW_Y + row * TILE_PX, TILE_PX, TILE_PX);
  }
  renderPlayer();

  // location chip, bottom-left of the view
  std::string place = UIKit::upper(game_map.getName());
  int chip_w = ui.textWidth(Font::Desc, place) + 16;
  int chip_h = 20 + 6;
  int chip_x = VIEW_X + 8, chip_y = VIEW_Y + VIEW_H - 8 - chip_h;
  ui.fillRect(chip_x - 1, chip_y - 1, chip_w + 2, chip_h + 2, Palette::OUTLINE);
  ui.fillRect(chip_x, chip_y, chip_w, chip_h, Color{24, 16, 20, 217});
  ui.text(Font::Desc, place, chip_x + 8, chip_y + 3, Palette::GOLD);
}

void HudView::renderPlayer() {
  // always at the view's player tile: the map scrolls around the player
  ui.blit(SpriteCatalog::PLAYER, VIEW_X + PLAYER_COL * TILE_PX,
          VIEW_Y + PLAYER_ROW * TILE_PX, TILE_PX, TILE_PX);
}

void HudView::renderCharacterPanel(const Player& player) {
  const int x = COL_X, y = CHAR_Y;
  ui.panel(x, y, COL_W, CHAR_H);

  // portrait frame with the 32 px sprite
  ui.fillRect(x + 8 - 1, y + 8 - 1, 44 + 2, 44 + 2, Palette::OUTLINE);
  ui.fillRect(x + 8, y + 8, 44, 44, Palette::PANEL_EDGE);
  ui.fillRect(x + 9, y + 9, 42, 42, Palette::SLOT_LIGHT);
  ui.blit(SpriteCatalog::PLAYER, x + 8 + 6, y + 8 + 6, 32, 32);
  ui.text(Font::Tiny, std::to_string(player.getGold()) + " $", x + 8, y + 60,
          Palette::GOLD);

  ui.text(Font::Label, UIKit::upper(player.getName()), x + 64, y + 8,
          Palette::GOLD);
  std::string lvl = "NV " + std::to_string(player.getLvl());
  ui.text(Font::Tiny, lvl, x + COL_W - 10 - ui.textWidth(Font::Tiny, lvl),
          y + 12, Palette::TEXT_DIM);

  const StatusTable& now = player.getStatus();
  const StatusTable& max = player.getBaseStatus();
  int required = player.getRequiredXP();
  unsigned int xp = player.getXp();
  unsigned int xp_max = required > 0 ? static_cast<unsigned int>(required) : 0;

  struct Row {
    const char* label;
    unsigned int value, max;
    Color fill, light;
    std::string text;
  } rows[] = {
      {"PV", now.getHP(), max.getHP(), Palette::RED, Palette::RED_LIGHT,
       std::to_string(now.getHP()) + "/" + std::to_string(max.getHP())},
      {"PM", now.getMP(), max.getMP(), Palette::BLUE, Palette::BLUE_LIGHT,
       std::to_string(now.getMP()) + "/" + std::to_string(max.getMP())},
      {"XP", xp, xp_max, Palette::GOLD, Palette::GOLD_LIGHT,
       std::to_string(xp_max > 0 ? 100 * xp / xp_max : 0) + "%"},
  };
  const int bar_x = x + 90, bar_w = COL_W - 90 - 80, bar_h = 8;
  int row_y = y + 32;
  for (const Row& r : rows) {
    ui.text(Font::Tiny, r.label, x + 64, row_y, Palette::TEXT);
    ui.bar(bar_x, row_y, bar_w, bar_h, r.value, r.max, r.fill, r.light);
    ui.text(Font::Value, r.text, bar_x + bar_w + 8, row_y - 4, Palette::TEXT);
    row_y += 16;
  }
}

void HudView::renderEquipmentPanel(const Player& player) {
  const int x = COL_X, y = EQUIP_Y;
  ui.panel(x, y, COL_W, EQUIP_H);
  ui.text(Font::Tiny, "EQUIPADO", x + 10, y + 10, Palette::GOLD);

  const int pitch = SLOT + 8;
  const int gx = x + 10, gy = y + 26;
  struct SlotPos {
    EquipSlot slot;
    int col, row;
  } slots[] = {
      {HELMET, 0, 0},   {CHESTPLATE, 1, 0}, {RIGHT_HAND, 2, 0},
      {LEGGINGS, 0, 1}, {BOOTS, 1, 1},      {LEFT_HAND, 2, 1},
  };
  SDL_Texture* sheet = ui.sprite(SpriteCatalog::EQUIP_SHEET);
  const int cell = SpriteCatalog::CELL;
  for (const SlotPos& s : slots) {
    int sx = gx + s.col * pitch, sy = gy + s.row * pitch;
    ui.slot(sx, sy, SLOT, SLOT);
    if (const ItemStack* st = player.getBag().getEquipped(s.slot)) {
      ui.blit(sheet, SpriteCatalog::equipColumn(s.slot) * cell,
              SpriteCatalog::equipRow(st->getItem().getRarity()) * cell, cell,
              cell, sx + 2, sy + 2, cell, cell);
    }
  }

  const int ax = x + 172;
  const StatusTable& st = player.getStatus();
  ui.text(Font::Tiny, "ATRIBUTOS", ax, y + 10, Palette::GOLD);
  struct Attr {
    const char* label;
    unsigned int value;
  } attrs[] = {{"ATQ", st.getAtk()},
               {"DEF", st.getDef()},
               {"VEL", st.getSpe()},
               {"SORTE", st.getLck()}};
  int ay = y + 30;
  for (const Attr& a : attrs) {
    ui.text(Font::Tiny, a.label, ax, ay + 4, Palette::TEXT);
    ui.text(Font::Value, std::to_string(a.value), ax + 64, ay, Palette::TEXT);
    ay += 18;
  }
}

void HudView::renderMinimapPanel() {
  const int x = COL_X, y = MAP_Y;
  ui.panel(x, y, COL_W, MAP_H);
  ui.text(Font::Tiny, "MAPA", x + 10, y + 10, Palette::GOLD);
  const int box_x = x + 8, box_y = y + 24;
  const int box_w = COL_W - 16, box_h = MAP_H - 24 - 8;
  ui.fillRect(box_x, box_y, box_w, box_h, Palette::OUTLINE);
  // TODO: draw the real explored rooms; this is the kit's sample minimap
  // (24x14 px), scaled by the largest whole factor that fits, and centered
  // Needs "seen" flags per room (GameMap flags "seen_<room>", set in
  // Room::enter) and a place for each room (rooms have no world
  // position: add one, or lay them out in a grid by id). Draw each seen
  // room as a small rect, the current one in Palette::GOLD.
  const int scale = std::max(1, std::min(box_w / 24, box_h / 14));
  const int w = 24 * scale, h = 14 * scale;
  ui.blit("sprites/ui/minimap.png", box_x + (box_w - w) / 2,
          box_y + (box_h - h) / 2, w, h);
}

void HudView::renderHotbarPanel() {
  const int x = COL_X, y = HOTBAR_Y;
  ui.panel(x, y, COL_W, HOTBAR_H);
  ui.text(Font::Tiny, "ATALHOS", x + 10, y + 10, Palette::GOLD);
  // TODO: bind items/skills to the hotbar; slots are empty until then
  // Add a hotbar to Player (4 slots, each an item id or skill id) and
  // keys 1-4 to Input. Here draw the icon of slot i; pressing key i
  // calls Game::useItem (item) or uses the skill.
  const int pitch = SLOT + 16;
  const int gx = x + (COL_W - (3 * pitch + SLOT)) / 2;
  for (int i = 0; i < 4; ++i) {
    int sx = gx + i * pitch, sy = y + 30;
    ui.slot(sx, sy, SLOT, SLOT);
    std::string key = std::to_string(i + 1);
    ui.text(Font::Tiny, key, sx + SLOT - 2 - ui.textWidth(Font::Tiny, key),
            sy + SLOT - 9, Palette::TEXT, true);
  }
}
