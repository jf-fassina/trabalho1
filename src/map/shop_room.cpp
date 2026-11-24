// WIP: onEnter
#include <map/shop_room.h>

void ShopRoom::onEnter(Game& game) {
  // TODO: shop entry (open the shop menu)
  // Game cannot push screens: set game_state = MENU (or a "shop open"
  // flag) and let ExploreScreen push a ShopScreen showing getStock();
  // the screen calls buy()/sell() below.
}

bool ShopRoom::buy(Player& player, const Item& item, unsigned int qnt) {
  // it e o iterador da pos do item
  // o .end() nao eres o ultimo item
  auto it = std::find_if(stock.begin(), stock.end(), [&](const auto& i) {
    return i.first.getId() == item.getId();
  });

  if (it == stock.end() || it->second < qnt)
    return false;

  // scoped if do c++17 uau
  if (unsigned int tot = item.getPrice() * qnt, g = player.getGold();
      tot <= g) {
    Bag b = player.getBag();
    // get retorna const ent nn da pra so fazer a.b.c(d,e)
    if (!b.add(item, qnt))
      return false;

    player.setGold(g - tot);
    player.setBag(b);
    it->second -= qnt;
    return true;
  }
  return false;
}

bool ShopRoom::sell(Player& player, const Item& item, unsigned int qnt) {
  if (Bag b = player.getBag(); b.rm(item, qnt)) {
    player.setGold(player.getGold() + qnt * item.getPrice() * 80 / 100);
    player.setBag(b);
    return true;
  }
  return false;
}

const std::vector<std::pair<Item, unsigned int>>& ShopRoom::getStock() const {
  return this->stock;
}
void ShopRoom::setStock(
    const std::vector<std::pair<Item, unsigned int>>& stock) {
  this->stock = stock;
}
