// DONE:
#ifndef _ROOM_SHOP_H
#define _ROOM_SHOP_H

#include <character/player.h>
#include <item/item.h>
#include <map/safe_room.h>
#include <reused.h>

class ShopRoom : public SafeRoom {
private:
  std::vector<std::pair<Item, unsigned int>> stock; // item, quantity left

public:
  void onEnter(Game& game) override;
  bool buy(Player& player, const Item& item, unsigned int qnt);
  bool sell(Player& player, const Item& item, unsigned int qnt);

  const std::vector<std::pair<Item, unsigned int>>& getStock() const;
  void setStock(const std::vector<std::pair<Item, unsigned int>>& stock);
};
#endif
