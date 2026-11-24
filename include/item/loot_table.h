// DONE:
#ifndef _LOOT_TABLE_H
#define _LOOT_TABLE_H

#include "character/status_table.h"
#include <item/item.h>
#include <reused.h>
#include <optional>

class LootTable {
private:
  unsigned int id;
  std::vector<Item> items;
  float drop_chance;

public:
  std::optional<Item> drop(const StatusTable& st) const;
  unsigned int getId() const;
  void setId(unsigned int id);
  const std::vector<Item> &getItems() const;
  void setItems(const std::vector<Item> &items);
  float getDropChance() const;
  void setDropChance(float drop_chance);
};

#endif
