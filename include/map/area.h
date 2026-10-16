#ifndef _AREA_H
#define _AREA_H

#include <map/room.h>
#include <reused.h>

class Area {
private:
  unsigned int id_area;
  std::string name;
  unsigned int toughness;
  std::vector<Room> rooms;

public:
  std::vector<Room> getRooms();
};
#endif
