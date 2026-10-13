#ifndef _MAP_SAVE_H
#define _MAP_SAVE_H

class MapSave {
public:
  std::string id_map;
  std::vector<NPCSave> npcs;
  std::vector<ItemSave> floor_items;
  std::map<std::string, bool> flags;
};
#endif
