#ifndef _ROOM_SHOP_H
#define _ROOM_SHOP_H

class ShopRoom {
private:
  std::vector<Item> stock;

public:
  bool buy(Player player, Item item);
  bool sell(Player player, Item item);
};
#endif
