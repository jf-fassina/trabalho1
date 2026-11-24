// DONE:
#ifndef _MAP_SAVE_H
#define _MAP_SAVE_H

#include <reused.h>
#include <save/item_save.h>
#include <save/npc_save.h>

class MapSave {
public:
  unsigned int id_map;
  std::vector<NPCSave> npcs;
  std::vector<ItemSave> floor_items;
  std::map<std::string, bool> flags;
};
#endif
