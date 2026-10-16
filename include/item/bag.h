#ifndef _BAG_H
#define _BAG_H

#include <item/item.h>
#include <item/item_stack.h>
#include <reused.h>
class Bag {
private:
  unsigned int capacity;
  std::vector<ItemStack> items;

public:
  bool add(Item item);
  bool rm(Item item);
};
#endif
