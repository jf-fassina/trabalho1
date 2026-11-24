// DONE:
#ifndef _BAG_SAVE_H
#define _BAG_SAVE_H

#include <reused.h>
#include <save/item_save.h>

class BagSave {
public:
  unsigned int capacity;
  std::vector<ItemSave> items;
};
#endif
