#ifndef _LOOT_TABLE_H
#define _LOOT_TABLE_H

#include <item/item.h>
#include <reused.h>

class LootTable {
private:
  unsigned int id;
  std::vector<Item> items;
  float drop_chance;

public:
  Item drop();
};

#endif
