#ifndef _GAME_MAP_H
#define _GAME_MAP_H

#include <reused.h>

class GameMap {
private:
  unsigned int id_map;
  std::string name;
  unsigned int lvl;
  Layout layout;
  std::vector<NPC> npcs;
  std::vector<Item> floor_items;
  Map<std::string, bool> flags;

public:
  void addNPC(NPC npc);
  void rmNPC(NPC npc);
  //gets/sets caso necessitar
};
#endif
