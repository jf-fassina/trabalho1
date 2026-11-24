// DONE:
#ifndef _MAP_OBJECT_H
#define _MAP_OBJECT_H

#include <reused.h>

// One placed composite object of a room (door, counter, chest, wagon...).
// Its definition (size, states, segment tiles, collision, interaction cells)
// is the entry named `def` in assets/data/objects.json; the segment tiles
// are already in the room's tile grid at (x, y), top-left cell.
class MapObject {
private:
  std::string id, def, state, facing, target_door;
  unsigned int x, y;
  int target_map, target_room; // -1 when the object links nowhere
  std::vector<unsigned int> loot; // item ids (chests)

public:
  bool isLink() const;

  const std::string &getId() const;
  void setId(const std::string &id);
  const std::string &getDef() const;
  void setDef(const std::string &def);
  const std::string &getState() const;
  void setState(const std::string &state);
  const std::string &getFacing() const;
  void setFacing(const std::string &facing);
  unsigned int getX() const;
  void setX(unsigned int x);
  unsigned int getY() const;
  void setY(unsigned int y);
  int getTargetMap() const;
  void setTargetMap(int target_map);
  int getTargetRoom() const;
  void setTargetRoom(int target_room);
  const std::string &getTargetDoor() const;
  void setTargetDoor(const std::string &target_door);
  const std::vector<unsigned int> &getLoot() const;
  void setLoot(const std::vector<unsigned int> &loot);
};
#endif
