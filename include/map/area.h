// DONE:
#ifndef _AREA_H
#define _AREA_H

#include <map/room.h>
#include <reused.h>

class Area {
private:
  unsigned int id_area, toughness;
  std::string name;
  std::vector<Room> rooms;

public:
  const std::vector<Room>& getRooms() const;
  void setRooms(const std::vector<Room>& rooms);
  unsigned int getId() const;
  void setId(unsigned int id_area);
  unsigned int getToughness() const;
  void setToughness(unsigned int toughness);
  const std::string& getName() const;
  void setName(const std::string& name);
};
#endif
