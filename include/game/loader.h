#ifndef _LOADER_H
#define _LOADER_H

class Loader {
private:
  std::string data_path;

public:
  GameMap loadGameMap(unsigned int id_map);
  Race loadRace(unsigned int id_race);
  CharClass loadClass(unsigned int id_class);
  Item loadItem(unsigned int id_item);
  NPC loadNPC(unsigned int id_npc);
};

#endif
