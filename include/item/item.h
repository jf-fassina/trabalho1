#ifndef _ITEM_H
#define _ITEM_H

#include <character/status_table.h>
#include <reused.h>

class Character; // Item::use takes it by reference only

enum Rarity { COMMON, UNCOMMON, RARE, EPIC, LEGENDARY };

enum EquipSlot : uint8_t {
  BAG = 1 << 0,        // 1
  RIGHT_HAND = 1 << 1, // 2
  LEFT_HAND = 1 << 2,  // 4
  HELMET = 1 << 3,     // 8
  CHESTPLATE = 1 << 4, // 16
  LEGGINGS = 1 << 5,   // 32
  BOOTS = 1 << 6,      // 64
  ACCESSORY = 1 << 7   // 128
};

class Item {
private:
  unsigned int id_item, stack_lim, price;
  std::string name, desc;
  StatusTable status;
  Rarity rarity;
  EquipSlot equip_slot;

public:
  unsigned int getItemStackLim();
  void use(Character& target);
};

#endif
