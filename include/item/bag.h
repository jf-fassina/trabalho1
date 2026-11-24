// DONE:
#ifndef _BAG_H
#define _BAG_H

#include <item/item.h>
#include <item/item_stack.h>
#include <reused.h>
class Bag {
private:
  unsigned int capacity;
  std::vector<ItemStack> items;
  friend class ShopRoom;
  friend class Item;

public:
  Bag();
  Bag(unsigned int cap);
  bool add(const Item& item, unsigned int quant);
  bool rm(const Item& item, unsigned int quantity = 1);
  ItemStack* findItemStack(const Item& item);
  // The equipped stack in slot, or nullptr.
  const ItemStack* getEquipped(EquipSlot slot) const;
  unsigned int getCapacity() const;
  void setCapacity(unsigned int capacity);
  const std::vector<ItemStack>& getItems() const;
  void setItems(const std::vector<ItemStack>& items);
};
#endif
