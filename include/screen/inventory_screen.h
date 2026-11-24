// DONE:
#ifndef _INVENTORY_SCREEN_H
#define _INVENTORY_SCREEN_H

#include <item/item.h>
#include <screen/screen.h>

class UIKit;

// Bag screen (the kit's Bag board) over the paused game: equipment doll at
// the left, the 5x3 BORNAL grid at the right.
class InventoryScreen : public Screen {
private:
  static constexpr int EQ_X = 24, EQ_Y = 24, EQ_W = 360, EQ_H = 492;
  static constexpr int BAG_X = 408, BAG_Y = 24, BAG_W = 528, BAG_H = 492;
  static constexpr int COLS = 5, ROWS = 3, SLOT = 96, PITCH = 102;
  static constexpr int GRID_X = BAG_X + 12, GRID_Y = BAG_Y + 50;

  int selected = 0; // bag slot

  int hit(float x, float y) const; // bag slot under the point, or -1
  void drawItem(UIKit& ui, const Item& item, int x, int y);
  void slotLabel(UIKit& ui, const char* label, int x, int y);

public:
  explicit InventoryScreen(ScreenManager& manager);

  void handleInput(const Input& input) override;
  void render(Renderer& renderer) override;
  bool isOverlay() const override;
};
#endif
