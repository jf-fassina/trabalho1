// DONE:
#ifndef _ITEM_STACK_H
#define _ITEM_STACK_H

#include <item/item.h>
#include <reused.h>

class ItemStack {
private:
  Item item;
  unsigned int quantity;
  bool equipped;

public:
  ItemStack();
  ItemStack(const Item& item, unsigned int quantity);
  bool addItem(unsigned int quantity);
  bool rmItem(unsigned int quantity);
  const Item& getItem() const;
  void setItem(const Item& item);
  unsigned int getQuantity() const;
  void setQuantity(unsigned int quantity);
  bool isEquipped() const;
  void setEquipped(bool equipped);
};

#endif
