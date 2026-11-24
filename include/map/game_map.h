// DONE:
#ifndef _GAME_MAP_H
#define _GAME_MAP_H

#include <item/item.h>
#include <character/npc.h>
#include <map/layout.h>
#include <reused.h>

class GameMap {
private:
  unsigned int id_map, lvl;
  std::string name;
  Layout layout;
  std::vector<NPC> npcs;
  std::vector<Item> floor_items;
  std::map<std::string, bool> flags;

public:
  void addNPC(const NPC& npc);
  void rmNPC(const NPC& npc);
  // the room with this id, in any area; throws std::out_of_range
  const Room& getRoom(unsigned int id_room) const;

  unsigned int getId() const;
  void setId(unsigned int id_map);
  unsigned int getLvl() const;
  void setLvl(unsigned int lvl);
  const std::string &getName() const;
  void setName(const std::string &name);
  const Layout &getLayout() const;
  void setLayout(const Layout &layout);
  const std::vector<NPC> &getNPCs() const;
  void setNPCs(const std::vector<NPC> &npcs);
  const std::vector<Item> &getFloorItems() const;
  void setFloorItems(const std::vector<Item> &floor_items);
  const std::map<std::string, bool> &getFlags() const;
  void setFlags(const std::map<std::string, bool> &flags);
};
#endif
