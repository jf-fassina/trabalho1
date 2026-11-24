// WIP: per-item icons
#include <render/renderer.h>
#include <render/sprite_catalog.h>
#include <screen/inventory_screen.h>
#include <screen/screen_manager.h>

InventoryScreen::InventoryScreen(ScreenManager& manager) : Screen(manager) {}

bool InventoryScreen::isOverlay() const { return true; }

int InventoryScreen::hit(float x, float y) const {
  for (int i = 0; i < COLS * ROWS; ++i) {
    const int sx = GRID_X + (i % COLS) * PITCH;
    const int sy = GRID_Y + (i / COLS) * PITCH;
    if (x >= sx && y >= sy && x < sx + SLOT && y < sy + SLOT)
      return i;
  }
  return -1;
}

void InventoryScreen::handleInput(const Input& input) {
  if (input.isBack() || input.isInventory()) {
    manager.pop();
    return;
  }
  int col = selected % COLS, row = selected / COLS;
  if (input.isLeft())
    col = (col + COLS - 1) % COLS;
  if (input.isRight())
    col = (col + 1) % COLS;
  if (input.isUp())
    row = (row + ROWS - 1) % ROWS;
  if (input.isDown())
    row = (row + 1) % ROWS;
  selected = row * COLS + col;

  bool confirm = input.isConfirm();
  if (input.isPointing()) {
    int slot = hit(input.getMouseX(), input.getMouseY());
    if (slot >= 0) {
      selected = slot;
      confirm = confirm || input.isClickLeft();
    }
  }
  Game& game = manager.getGame();
  if (confirm &&
      selected < static_cast<int>(game.getPlayer().getBag().getItems().size()))
    game.useItem(static_cast<unsigned int>(selected));
}

// gear: equipment sheet cell (column = kind, row = tier); bag-only items
// (consumables) use a 16 px icon
void InventoryScreen::drawItem(UIKit& ui, const Item& item, int x, int y) {
  if (item.getEquipSlot() == BAG) {
    // TODO: per-item icon once Loader reads item data
    // Loader reads items.json now. Add an "icon" field (index in
    // icons_16.png) to items.json and to Item (getIcon/setIcon), read it
    // in Loader, and use it here instead of the fixed 7 (cuia).
    const int icon = SpriteCatalog::ICON;
    ui.blit(ui.sprite(SpriteCatalog::ICONS), 7 * icon, 0, icon, icon, x + 24,
            y + 24, 48, 48);
  } else {
    const int cell = SpriteCatalog::CELL;
    ui.blit(ui.sprite(SpriteCatalog::EQUIP_SHEET),
            SpriteCatalog::equipColumn(item.getEquipSlot()) * cell,
            SpriteCatalog::equipRow(item.getRarity()) * cell, cell, cell, x, y,
            SLOT, SLOT);
  }
}

void InventoryScreen::slotLabel(UIKit& ui, const char* label, int x, int y) {
  ui.text(Font::Tiny, label, x + (SLOT - ui.textWidth(Font::Tiny, label)) / 2,
          y + SLOT - 14, Palette::TEXT_DIM, true);
}

void InventoryScreen::render(Renderer& renderer) {
  renderer.setLogical(Renderer::MENU_W, Renderer::MENU_H);
  UIKit& ui = renderer.getUI();
  const Player& player = manager.getGame().getPlayer();
  ui.fillRect(0, 0, Renderer::MENU_W, Renderer::MENU_H, Color{0, 0, 0, 170});

  // equipped: paper doll
  ui.panel(EQ_X, EQ_Y, EQ_W, EQ_H, 3);
  ui.text(Font::Label, "EQUIPADO", EQ_X + 24, EQ_Y + 18, Palette::GOLD);
  struct Doll {
    const char* label;
    int slot; // EquipSlot, 0 = none yet
    int x, y;
  } doll[] = {
      {"CABEÇA", HELMET, 132, 50},     {"MÃO D", RIGHT_HAND, 24, 158},
      {"PEITO", CHESTPLATE, 132, 158}, {"MÃO E", LEFT_HAND, 240, 158},
      {"PERNAS", LEGGINGS, 132, 266},  {"BOLEAD.", 0, 240, 266},
      {"BOTAS", BOOTS, 132, 374},      {"EXTRA", ACCESSORY, 240, 374},
  };
  for (const Doll& d : doll) {
    const int x = EQ_X + d.x, y = EQ_Y + d.y;
    ui.slot(x, y, SLOT, SLOT, false, 3);
    if (d.slot != 0)
      if (const ItemStack* st =
              player.getBag().getEquipped(static_cast<EquipSlot>(d.slot)))
        drawItem(ui, st->getItem(), x, y);
    slotLabel(ui, d.label, x, y);
  }
  ui.slot(EQ_X + 24, EQ_Y + 266, SLOT, SLOT, false, 3);
  ui.blit(SpriteCatalog::PLAYER, EQ_X + 24, EQ_Y + 266, SLOT, SLOT);

  // bag grid
  const Bag& bag = player.getBag();
  const std::vector<ItemStack>& items = bag.getItems();
  ui.panel(BAG_X, BAG_Y, BAG_W, BAG_H, 3);
  ui.text(Font::Label, "BORNAL", BAG_X + 24, BAG_Y + 18, Palette::GOLD);
  std::string count =
      std::to_string(items.size()) + "/" + std::to_string(bag.getCapacity());
  ui.text(Font::Label, count,
          BAG_X + BAG_W - 24 - ui.textWidth(Font::Label, count), BAG_Y + 18,
          Palette::TEXT);
  for (int i = 0; i < COLS * ROWS; ++i) {
    const int x = GRID_X + (i % COLS) * PITCH;
    const int y = GRID_Y + (i / COLS) * PITCH;
    ui.slot(x, y, SLOT, SLOT, i == this->selected, 3);
    if (i >= static_cast<int>(items.size()))
      continue;
    const ItemStack& st = items[i];
    drawItem(ui, st.getItem(), x, y);
    if (st.isEquipped())
      ui.text(Font::Tiny, "E", x + 8, y + 6, Palette::GOLD, true);
    if (st.getQuantity() > 1) {
      std::string q = "x" + std::to_string(st.getQuantity());
      ui.text(Font::Tiny, q, x + SLOT - 8 - ui.textWidth(Font::Tiny, q),
              y + SLOT - 14, Palette::GOLD, true);
    }
  }

  // description of the selected stack
  const int dx = BAG_X + 12, dy = BAG_Y + 366, dw = 504, dh = 108;
  ui.fillRect(dx - 3, dy - 3, dw + 6, dh + 6, Palette::OUTLINE);
  ui.fillRect(dx, dy, dw, dh, Palette::SLOT_BG);
  ui.fillRect(dx, dy, dw, 3, Palette::SLOT_SHADOW);
  ui.fillRect(dx, dy, 3, dh, Palette::SLOT_SHADOW);
  if (this->selected < static_cast<int>(items.size())) {
    const Item& item = items[this->selected].getItem();
    ui.text(Font::Label, UIKit::upper(item.getName()), dx + 15, dy + 12,
            Palette::GOLD);
    ui.textWrapped(Font::Body, item.getDesc(), dx + 15, dy + 38, dw - 30,
                   Palette::TEXT);
  }
  const std::string hint = "SETAS ESCOLHER · Z USAR · I FECHAR";
  ui.text(Font::Tiny, hint, BAG_X + BAG_W - ui.textWidth(Font::Tiny, hint),
          Renderer::MENU_H - 14, Palette::TEXT_DIM, true);
}
