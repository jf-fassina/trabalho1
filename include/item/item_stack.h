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
  bool addItem(unsigned int quantity);
  bool rmItem(unsigned int quantity);
};

#endif
