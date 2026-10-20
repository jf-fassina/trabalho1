#ifndef _ROOM_SHOP_H
#define _ROOM_SHOP_H

#include <character/player.h>
#include <item/item.h>
#include <map/safe_room.h>
#include <reused.h>

class ShopRoom : public SafeRoom {
private:
  std::vector<Item> stock;

public:
  void onEnter(Game& game) override;
  bool buy(Player& player, const Item& item);
  bool sell(Player& player, const Item& item);

  const std::vector<Item> &getStock() const;
  void setStock(const std::vector<Item> &stock);
};
#endif
