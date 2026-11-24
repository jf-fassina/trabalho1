// REFAC: use() takes itself as a parameter
#ifndef _ITEM_H
#define _ITEM_H

#include <character/status_table.h>
#include <reused.h>

class Character; // Item::use takes it by reference only
class Bag;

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
  unsigned int getItemStackLim() const;
  void use(Character& target, Item& item, Bag& bag);

  unsigned int getId() const;
  void setId(unsigned int id_item);
  unsigned int getPrice() const;
  void setPrice(unsigned int price);
  const std::string& getName() const;
  void setName(const std::string& name);
  const std::string& getDesc() const;
  void setDesc(const std::string& desc);
  const StatusTable& getStatus() const;
  void setStatus(const StatusTable& status);
  Rarity getRarity() const;
  void setRarity(Rarity rarity);
  EquipSlot getEquipSlot() const;
  void setEquipSlot(EquipSlot equip_slot);
  unsigned int getStackLim() const;
  void setStackLim(unsigned int stack_lim);
};

#endif
