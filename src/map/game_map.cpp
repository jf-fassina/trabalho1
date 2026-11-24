// DONE:
#include <map/game_map.h>

void GameMap::addNPC(const NPC& npc) { this->npcs.push_back(npc); }

void GameMap::rmNPC(const NPC& npc) {
  npcs.erase(std::remove_if(
                 this->npcs.begin(), this->npcs.end(),
                 [&](const NPC& n) { return n.getIdNpc() == npc.getIdNpc(); }),
             this->npcs.end());
}

const Room& GameMap::getRoom(unsigned int id_room) const {
  for (const Area& area : this->layout.getAreas())
    for (const Room& room : area.getRooms())
      if (room.getId() == id_room)
        return room;
  throw std::out_of_range("GameMap::getRoom: room id not found");
}

unsigned int GameMap::getId() const { return this->id_map; }
void GameMap::setId(unsigned int id_map) { this->id_map = id_map; }
unsigned int GameMap::getLvl() const { return this->lvl; }
void GameMap::setLvl(unsigned int lvl) { this->lvl = lvl; }
const std::string& GameMap::getName() const { return this->name; }
void GameMap::setName(const std::string& name) { this->name = name; }
const Layout& GameMap::getLayout() const { return this->layout; }
void GameMap::setLayout(const Layout& layout) { this->layout = layout; }
const std::vector<NPC>& GameMap::getNPCs() const { return this->npcs; }
void GameMap::setNPCs(const std::vector<NPC>& npcs) { this->npcs = npcs; }
const std::vector<Item>& GameMap::getFloorItems() const {
  return this->floor_items;
}
void GameMap::setFloorItems(const std::vector<Item>& floor_items) {
  this->floor_items = floor_items;
}
const std::map<std::string, bool>& GameMap::getFlags() const {
  return this->flags;
}
void GameMap::setFlags(const std::map<std::string, bool>& flags) {
  this->flags = flags;
}
